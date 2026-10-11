#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <string.h>
#include <sqlite3.h>
#include <sys/stat.h>
#include "database.h"
#include "arg_parser.h"



int main(int argc, char *argv[])
{	

	
	database_init();

	char *command = argv[1];
	
	if(strcmp(command, "group") == 0)
	{

		handle_group(argc -1, argv +1);
		



	}else if(strcmp(command, "domain") == 0)
	{

		handle_domain(argc -1, argv +1);


	}else if(strcmp(command, "session") == 0)
	{

		
		//printf("Handle session");

		handle_session(argc -1, argv +1);



	} else if((strcmp(command, "help") == 0) || (strcmp(command, "-h") == 0) || (strcmp(command, "--help") == 0)  )
	{	

		printf("Focus has three main commands:\n\n   group: managing blocking groups\n   domain: managing url domains assigned to a group\n   session: managing blocking sessions\n");
		printf("\n");
		printf("Focus is based on positional arguments. ");
		printf("Use 'focus <command> help' for actions that can be used for each subcommand.\n");

	}else{

		printf("focus: '%s' is not a focus command. See 'focus help' or 'focus --help' or 'focus -h'.\n", command);


	}

	



	return 0;
	
}
