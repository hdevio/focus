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
					

					prepend(session_manager, tfd, session_id );

					
					print_list(session_manager);
					free(receive_msg);
					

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
			// else if(events[n].data.fd == client_fd)
			// {

			// 	while(1)
			// 	{



			// 		read(client_fd, buffer, sizeof(buffer));

			// 		break;



			// 	}
			// 	printf("Do database operation\n");
			// 	printf("start timer\n");
			// 	sleep(10);
			// 	printf("timer finish\n");

			// 	}


			}



		}






































/*
	client_fd = accept(socket_fd, NULL, NULL);


	//Main loop

	while(1)
	{



		read(client_fd, buffer, sizeof(buffer));

		break;



	}


	//deserialize message

	struct focus_message *receive_msg = malloc(sizeof(struct focus_message));

	deserializer(buffer, receive_msg);


	

	if(receive_msg->type == SUBCMD_SESSION)
	{


		if(receive_msg->option == SESSION_OPT_START)
		{	

			char group_name[151];
			char time_unit[8];
			char time_value_str[5];
			int time_value = 0;
			//TODO: need to think about how to assign
			// the parsed values into variables. Might 
			// need to use calloc or realloc for first two.
			// The time value needs to be casted to int before assigning?
			//Time unit can use an enum or a lookup?

			int position= 0;
			for(int i=0; receive_msg->data[i] != '|'; i++)
			{
			 	//printf("data%d:%c\n", i, receive_msg->data[i]);
			 	group_name[i] = receive_msg->data[i];
			 	position++;
			}
			

			for (int j = position+1, jj=0; receive_msg->data[j] != '|'; j++, jj++)
			{	
				time_unit[jj] = receive_msg->data[j];
			 	position++;
				
			}
			
			
			for (int k = position+1+1, kj = 0; receive_msg->data[k] != '\0'; k++, kj++)
			{	
				
				time_value_str[kj] = receive_msg->data[k];
			 	position++;
				
			}
			
			
			
			time_value = atoi(time_value_str);
			
			int time_value_secs = 0;
			
			
			time_value_secs = convert_time_to_seconds_int(time_unit, time_value);

			
			printf("DOING DATABASE OPERATION\n");

			printf("SEND PACKET TO PYTHON SERVICE\n");

			


			struct itimerspec tpc;
			uint64_t expiration;
			int tfd = timerfd_create(CLOCK_MONOTONIC, 0);


			tpc.it_value.tv_sec = time_value_secs;
			tpc.it_value.tv_nsec = 0;
			tpc.it_interval.tv_sec = 0;
			tpc.it_interval.tv_nsec = 0;

			timerfd_settime(tfd, 0, &tpc, NULL);

			ssize_t s = 0;

			s = read(tfd, &expiration, sizeof(expiration));

			if (s == sizeof(expiration)) 
			{
        		printf("Block session expired.\n");
    		}

    		close(tfd);




		}


	}





	free(receive_msg);

	*/







	return 0;
}
