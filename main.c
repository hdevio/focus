#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <string.h>
#include <sqlite3.h>
#include <sys/stat.h>
#include "database.h"
#include "arg_parser.h"



int main(int argc, char *argv[])
{	

	
	// database_init();

	char *command = argv[1];
	
	if(strcmp(command, "group") == 0)
	{

		handle_group(argc -1, argv +1);
		



	}else if(strcmp(command, "domain") == 0)
	{

		handle_domain(argc -1, argv +1);


	}else if(strcmp(command, "session") == 0)
	{

		
		printf("Handle session");


	}

	



	return 0;
	
}
