#include "helper.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>



int convert_time_to_seconds_int(char *time_unit, int time_value)
{




	if(strcmp(time_unit, "minutes") == 0)
	{

		int time_value_secs = time_value * 60;
		return time_value_secs;
			
	} else if(strcmp(time_unit, "hours") == 0)
	{

		int time_value_secs = 60 * 60 * time_value;
		return time_value_secs;


	}else
	{

		printf("unknown time unit\n");
		return -1;


	}


}
