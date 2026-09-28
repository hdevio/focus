#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <string.h>
#include <sqlite3.h>
#include <sys/stat.h>
#include "database.h"
#include <getopt.h>
#include "subcommand_handlers.h"


int main(int argc, char *argv[])
{	
	

	database_init();

	char *command = argv[1];
	
	if(strcmp(command, "create-group") == 0)
	{

		handle_group(argc -1, argv +1);
		



	}else if(strcmp(command, "remove-group") == 0)
	{

		printf("remove group" );


	}else if(strcmp(command, "add-url") == 0)
	{

		printf("URL: %s\n GROUP: %s\n", argv[2], argv[3]);



	}


	return 0;
	
}
