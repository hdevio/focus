#define _XOPEN_SOURCE 700
#include <stdio.h>
#include <string.h>
#include <time.h>



int main(int argc, char *argv[])
{	
	char *cmd = argv[1];
	char *datetime = argv[2];

	printf("%s\n", cmd );
	printf("%s\n", datetime );

	// if(strcmp(cmd == ""))

	//blocking finishing time
	struct tm time_struct;
	time_t finish_time;

	strptime(datetime, "%Y-%m-%d %H:%M:%S", &time_struct);	
	printf("finish dst: %d\n", time_struct.tm_isdst);

	//I've set this to -1 to let mktime determine whether daylight saving applies, so it's easier to make the unix timestamp comparsion.  
	time_struct.tm_isdst = -1;
	finish_time = mktime(&time_struct);
 	
 	
	while(finish_time > time(NULL))
	{


	}
	printf("finished block");




	return 0;
	
}
