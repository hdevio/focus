#include <stdio.h>
#include <curl/curl.h>
#include <string.h>
#include "database.h"
#include <stdlib.h>
#include "groups.h"
#include "domains.h"
//#include "../ipc/protocol.h"
#include "../ipc/serializer.c"
#include "../ipc/helper.c"

#include <sys/un.h>
#include <sys/socket.h>
#include <errno.h>
#include <unistd.h>
#include <stdint.h>
#include <time.h>
#include "sessions.h"


// 

//
int validate_url(char *url)
{


	CURL *curl = curl_easy_init();
	CURLcode result;
	if(curl)
	{
		
		curl_easy_setopt(curl, CURLOPT_URL, url);
		curl_easy_setopt(curl, CURLOPT_NOBODY, 1L);
		result = curl_easy_perform(curl);

		curl_easy_cleanup(curl);


	}

	if(result == CURLE_OK)
	{

		return 0;

	}else
	{

		return -1;

	}



}



int handle_group(int argc, char **argv)
{

	if(argc > 4)
	{

		printf("Too many args");

		return -1;


	}
	char *action = NULL;
	char *first_action_value = NULL;
	char *second_action_value = NULL; 

	action = argv[1];
	first_action_value = argv[2];
	second_action_value = argv[3];

	//validate input

	if(action == NULL){

		printf("action empty\n");

		return -1;
	}
	if (first_action_value == NULL && strcmp(action, "help") != 0 && strcmp(action, "read") != 0)
	{
		printf("action value missings\n");

		return -1;
	}

	if(strcmp(action, "edit") == 0 && second_action_value == NULL)
	{

		printf("missing new value\n");
		return -1;

	}

	

	//parse subcommand
	if(strcmp(action, "add") == 0)
	{
        
		int result = read_group(first_action_value);
		 

		if(result)
		{

			printf("Group name already in use\n");
			exit(0);


		}else
		{

			add_group(first_action_value);

		}
		
		


	}else if(strcmp(action, "remove") == 0)
	{

		int result = read_group(first_action_value);
		int group_id_session = read_session(result);


		if(!result)
		{


			printf("Group doesn't exist. Use 'focus add <group_name>' to add a new group.\n");
			exit(0);



		}


		if((result) && (!group_id_session))
		{

			
			remove_group(result);
			//printf("remove \n");


		}

		if((result) && (group_id_session))
		{

			
			
			printf("cannot remove during a block session \n");
			exit(0);


		}



	}else if(strcmp(action, "edit") == 0 && second_action_value != NULL)
	{

		
		int result = read_group(first_action_value);
		int group_id_session = read_session(result);


		if(!result)
		{


			printf("Group doesn't exist. Use 'focus add <group_name>' to add a new group.\n");
			exit(0);



		}


		if((result) && (!group_id_session))
		{

			
			edit_group(result, second_action_value);
			//printf("edit \n");


		}

		if((result) && (group_id_session))
		{

			
			
			printf("cannot edit during a block session \n");
			exit(0);


		}




	}else if(strcmp(action, "read") == 0)
	{


		read_all_groups();

	} 

	else if(strcmp(action, "help") == 0)
	{


		printf("The group subcommand has four main actions:\n\n    add: adds a new group to the database. E.g. focus group add <group_name>\n    remove: remove a group from the database. E.g. focus group remove <group_name>\n    read: reads all groups in the database. E.g. focus group read\n    edit: edit an existing group name. E.g. focus group edit <current group name> <new group name>\n");

	}






}

int handle_domain(int argc, char **argv)
{


	if(argc > 5)
	{

		printf("Too many args\n");

		return -1;


	}
	char *action = NULL;
	char *group_name = NULL;
	char *first_action_value = NULL;
	char *second_action_value = NULL;
	 

	action = argv[1];
	group_name = argv[2];
	first_action_value = argv[3];
	second_action_value = argv[4];


	if(action == NULL){

		printf("action empty\n");

		return -1;
	}

	if(group_name == NULL){

		printf("group name empty\n");

		return -1;

	}

	if (first_action_value == NULL && strcmp(action, "help") != 0 && strcmp(action, "read") != 0)
	{
		printf("action value missings\n");

		return -1;
	}

	if(strcmp(action, "edit") == 0 && second_action_value == NULL)
	{

		printf("missing new value\n");
		return -1;

	}



	//parse subcommand
	if(strcmp(action, "add") == 0)
	{
        
		int group_id = read_group(group_name);
		

		if(!group_id)
		{

			printf("Group doesn't exist. Use 'focus add <group_name>' to add a new group.\n");
			exit(0);

		}


		int is_valid = validate_url(first_action_value);

		if(is_valid != 0)
		{

			printf("Not valid URL\n");
			exit(0);


		}

		int group_url = read_group_domain(first_action_value, group_id);

		

		if(group_url)
		{

			printf("Domain is already in the group\n");
			exit(0);

		}

		add_domain(first_action_value, group_id);
		 


		
		
	}else if(strcmp(action, "remove") == 0)
	{



		int group_id = read_group(group_name);
		int group_id_session = read_session(group_id);



		if(!group_id)
		{

			printf("Group doesn't exist. Use 'focus add <group_name>' to add a new group.\n");
			exit(0);

		}

		if((group_id) && (group_id_session))
		{

			printf("Cannot remove during a block session\n");
			exit(0);


		}


		if((group_id) && (!group_id_session))
		{

			int group_url = read_group_domain(first_action_value, group_id);

			if(group_url)
			{

				remove_domain(group_url);

			}


		}


		

	}else if(strcmp(action, "edit") == 0 && second_action_value != NULL)
	{

		int group_id = read_group(group_name);
		int group_id_session = read_session(group_id);
		

		if(!group_id)
		{

			printf("Group doesn't exist. Use 'focus add <group_name>' to add a new group.\n");
			exit(0);

		}

		if((group_id) && (group_id_session))
		{

			printf("Cannot edit during a block session\n");
			exit(0);


		}

		if((group_id) && (!group_id_session))
		{


			int group_url = read_group_domain(first_action_value, group_id);

			if(group_url)
			{

		

			int is_valid = validate_url(second_action_value);

			if(is_valid != 0)
			{

				printf("Not valid URL\n");
				exit(0);


			}

			edit_domain(group_url, second_action_value);


			}



			


		}

	} else if(strcmp(action, "read") == 0)
	{


		//read_all_groups();


		int group_id = read_group(group_name);
		// printf("%d\n", group_id);
		if(group_id)
		{


			read_all_group_domains(group_id);

		}else{


			printf("Group doesn't exist. Use 'focus add <group_name>' to add a new group.\n");
			exit(0);

		}
		

	} 

	else if(strcmp(action, "help") == 0)
	{


		printf("HELP SECTION\n");

	}





}


int handle_session(int argc, char **argv)
{



	if(argc > 5)
	{

		printf("Too many args\n");

		return -1;


	}
	char *action = NULL;
	char *group_name = NULL;
	char *first_action_value = NULL;
	char *second_action_value = NULL;
	 

	action = argv[1];
	group_name = argv[2];
	first_action_value = argv[3];
	second_action_value = argv[4];


	if(action == NULL){

		printf("action empty\n");

		return -1;
	}

	if(group_name == NULL){

		printf("group name empty\n");

		return -1;

	}

	if (first_action_value == NULL && strcmp(action, "help") != 0)
	{
		printf("action value missings\n");

		return -1;
	}

	


	if(strcmp(action, "start") == 0)
	{


		printf("start session\n");

		int group_id = read_group(group_name);

		if(!group_id)
		{

			printf("Group doesn't exist. Use 'focus add <group_name>' to add a new group.\n");
			exit(0);

		}


		int group_id_session = read_session(group_id);

		if(group_id_session)
		{

			printf("Session is already active\n");
			exit(0);

		}





		int socket_fd;
		struct sockaddr_un addr;
		ssize_t bytes;
		uint8_t buffer[MAX_PACKET_SIZE];

		struct focus_message *send_msg = malloc(sizeof(struct focus_message));


		//TODO: Need to create and init function for serializer and deserializer
		send_msg->version = VERSION;
		send_msg->type = SUBCMD_SESSION;
		send_msg->option = SESSION_OPT_START;
		send_msg->packet_len = 1;
		send_msg->packet_terminate = PACKET_TERMINATED;

		
		char *time_unit = first_action_value;
		char *time_value = second_action_value;

		 
		int duration = convert_time_to_seconds_int(time_unit, atoi(time_value) );
		time_t now = time(NULL);

		long expiration = now + duration;

		

		int session_id = start_session(group_id, now, expiration );

		//printf("session id: %d\n", session_id);

		char data[MAX_PACKET_SIZE - MIN_PACKET_SIZE];
		snprintf(data, sizeof(data), "%d|%d", session_id, duration);

		//printf("%s\n", data);

		
		send_msg->data = data;

		serializer(buffer, send_msg);


		//build socket
		socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);

		if(  socket_fd== -1)
		{

			printf("error obtaining socket");
			exit(-1);


		}

		memset(&addr, 0, sizeof(struct sockaddr_un));
		addr.sun_family = AF_UNIX;
		strncpy(addr.sun_path, SOCK_PATH, sizeof(addr.sun_path) -1);


		if(connect(socket_fd, (struct sockaddr*)&addr, sizeof(struct sockaddr_un)) == -1)
		{
			printf("error connecting to the server");
			exit(-1);


		}

		


		write(socket_fd, buffer, sizeof(buffer));


		free(send_msg);
		
		


	}

	

	
	
	

	return 0;






























}

