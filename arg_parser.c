#include <stdio.h>
#include <curl/curl.h>
#include <string.h>
#include "database.h"
#include <stdlib.h>
#include "groups.h"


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

		printf("Valid\n" );

	}else
	{

		printf("Not Valid\n");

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

		printf("missing new value");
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

		if(result)
		{

			
			remove_group(result);


		}else
		{

			

			printf("Group doesn't exist. Use 'focus add <group_name>' to add a new group.\n");
			exit(0);
		}

		


	}else if(strcmp(action, "edit") == 0 && second_action_value != NULL)
	{

		
		int result = read_group(first_action_value);
		 

		if(result)
		{

			
			edit_group(result, second_action_value);


		}else
		{

			

			printf("Group doesn't exist. Use 'focus add <group_name>' to add a new group.\n");
			exit(0);
		}





	} else if(strcmp(action, "read") == 0)
	{


		read_all_groups();

	} 

	else if(strcmp(action, "help") == 0)
	{


		printf("HELP SECTION\n");

	}






}

int handle_domain(int argc, char **argv)
{


	printf("SUBCOMMAND: %s\n", argv[1]);
	printf("%s\n", argv[2] );
	printf("%s\n", argv[3]);
}


