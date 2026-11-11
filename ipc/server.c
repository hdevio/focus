#include <sys/un.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include "protocol.h"
#include <sys/timerfd.h>
#include "helper.h"
#include <sys/epoll.h>
#include "linked-list.h" 




int main()
{	



	//TODO: IF THE DAEMON CRASHES, OR THE COMPUTER IS TURNED OFF, THE LINKED LIST AND FILE DESCRIPTORS WILL BE LOST.
	//      NEED TO ADD A START UP FUNCTION THAT CHECKS IF ANY SESSIONS HAVE EXPIRED WHILST THE MACHINE WAS OFF. 
	//      IF ANY HAVEN'T FINISHED, I NEED TO REBUILD THE LINKED LIST WITH NEW FILE DESCRIPTORS.

	Linked_List *session_manager = linked_list_init();

	/*

	I was going to create a search_by_index and update_tfd function to the linked list header, so I could pass the 
	to the timer fd function. Seemed a lot of searching though and I thought it would be easier to store the results from get_sessions
	in a array of structs. Then loop through to build the linked list and at the same time rebuild the timer fds.
	In that case, it might be easier to move to a dynamic array or hash table later on to manage sessions, rather than using a linked list.

	*/

	SessionResult rows[100];
	int row_count;

	get_sessions(rows, &row_count);
	


	int socket_fd, client_fd;
	struct sockaddr_un addr;
	ssize_t bytes;
	uint8_t buffer[MAX_PACKET_SIZE];



	socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if( socket_fd == -1)
	{

		printf("error obtaining socket");
		exit(-1);


	}

	if(remove(SOCK_PATH) && errno != ENOENT)
	{
		printf("error removing path");
		exit(-1);

	}

	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SOCK_PATH, sizeof(addr.sun_path) -1);

	if(bind(socket_fd, (struct sockaddr *)&addr , sizeof(struct sockaddr_un)) == -1)
	{

		printf("Error binding socket");
		exit(-1);

	}

	if(listen(socket_fd, 3) == -1)
	{

		printf("error listening for socket");
		exit(-1);


	}

	struct epoll_event ev, events[10];
	int epollfd;

	epollfd = epoll_create1(0);
	if(epollfd == -1)
	{

		printf("epoll instance error\n");
		exit(-1);

	}


	ev.events = EPOLLIN;
	ev.data.fd = socket_fd;


	if(epoll_ctl(epollfd, EPOLL_CTL_ADD, socket_fd, &ev) == -1)
	{

		printf("epoll etl error");
		exit(-1);

	}

    //rebuild timer fds
	for(int i = 0; i < row_count; i++)
	{
		// printf("Session id: %d\n", rows[i].session_id);
		// printf("duration: %d\n", rows[i].duration);




		
		struct itimerspec tpc_t;
		int rebuilt_tfd = timerfd_create(CLOCK_MONOTONIC, 0);


		tpc_t.it_value.tv_sec = rows[i].duration;
		tpc_t.it_value.tv_nsec = 0;
		tpc_t.it_interval.tv_sec = 0;
		tpc_t.it_interval.tv_nsec = 0;

		timerfd_settime(rebuilt_tfd, 0, &tpc_t, NULL);

					
	    ev.events = EPOLLIN;
	    ev.data.fd = rebuilt_tfd;

	    if(epoll_ctl(epollfd, EPOLL_CTL_ADD, rebuilt_tfd, &ev) == -1)
		{

			printf("epoll etl error");
			exit(-1);

		}
		

		prepend(session_manager, rebuilt_tfd, rows[i].session_id, rows[i].duration);

		
		

	}

	print_list(session_manager);


   //main daemon loop
	for(;;)
	{


		int nfds = epoll_wait(epollfd, events, 10, -1);
		if(nfds == -1)
		{

			printf("error reading events\n");
			exit(-1);

		}

		for(int n = 0; n < nfds; n++)
		{

			if(events[n].data.fd == socket_fd )
			{

				client_fd = accept(socket_fd, NULL, NULL);


				
			    while(1)
					{



						read(client_fd, buffer, sizeof(buffer));

						break;



					}
					

					struct focus_message *receive_msg = malloc(sizeof(struct focus_message));

					deserializer(buffer, receive_msg);



					if(receive_msg->type == SUBCMD_SESSION)
					{

						//session start for browser blocking 
						if(receive_msg->option == SESSION_OPT_START)	
						{				
							char session_id_str[10];
							int session_id;

							char duration_str[20];
							int duration;

							int position= 0;

							for(int i=0; receive_msg->data[i] != '|'; i++)
							{
							 	//printf("data%d:%c\n", i, receive_msg->data[i]);
							 	session_id_str[i] = receive_msg->data[i];
							 	position++;
							}
							

							for (int j = position+1, jj=0; receive_msg->data[j] != '\0'; j++, jj++)
							{	
								duration_str[jj] = receive_msg->data[j];
								//printf("data%d:%c\n", jj, receive_msg->data[j]);
							 	position++;
						
							}


							session_id = atoi(session_id_str);
							duration = atoi(duration_str);
							
						
							
							struct itimerspec tpc;
							int tfd = timerfd_create(CLOCK_MONOTONIC, 0);


							tpc.it_value.tv_sec = duration;
							tpc.it_value.tv_nsec = 0;
							tpc.it_interval.tv_sec = 0;
							tpc.it_interval.tv_nsec = 0;

							timerfd_settime(tfd, 0, &tpc, NULL);

										
						    ev.events = EPOLLIN;
						    ev.data.fd = tfd;

						    if(epoll_ctl(epollfd, EPOLL_CTL_ADD, tfd, &ev) == -1)
							{

								printf("epoll etl error");
								exit(-1);

							}
							

							prepend(session_manager, tfd, session_id, duration);

							
							print_list(session_manager);
							free(receive_msg);
						}			

						//Another if block for a request to start a block session for 
						//desktop apps. I need think about how this would work within the current
						//structure.
						//Could it create a timer file descriptor and add it to the epoll queue and
						//session manager. Then have a while loop that checks the session manager each
						//loop to see if the timerfd is still within the session manager? 
						//Once removed, the loop finishes. However, a couple of issues:

						//1) This potentially spawns one while loop per session, move away
						//from the current design for fire and forget. 
						//2) this would make it harder to rebuild in the event of a crash or
						//restart of the daemon. It's quite simple to rebuild the state of the
						//website sessions.
						//Could it contact another daemon service? But that moves away from my
						//original purpose of having a central daemon to coordinate and manage sessions.
						//
						/*
							
							while(search_by_fd(session_manager, tfd))
							{
	
								*********************************************
								  APP BLOCKING LOGIC. USES THE /proc search  
								  and kill() logic I built in another project.		
								*********************************************

							


							}


						


						*/  




					}	

			}
			else if(events[n].data.fd == search_by_fd(session_manager, events[n].data.fd))
			{	
				int tfd = events[n].data.fd;
				int session_id;
				uint64_t expiration;
				ssize_t s = 0;
				s = read(tfd, &expiration, sizeof(expiration));

				if (s == sizeof(expiration)) 
				{
	        		printf("Block session expired. Tfd: %d\n", tfd);
	        		int session_id = search_by_session_id(session_manager, tfd);
	        		update_session(session_id);
	        		remove_by_fd(session_manager, tfd);	
	        		close(tfd);
	    		}
	    		printf("Updated session list:\n");
	    		print_list(session_manager);
	    		




			}


		}



	}





	return 0;
}
