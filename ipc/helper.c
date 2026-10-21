#include "database.h"
#include "helper.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sqlite3.h> 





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
//Might need to be in sessions.c, but this is specific to the ipc app and not the cli
int update_session(int session_id)
{


	char *db_name = DATABASE_NAME;
	sqlite3 *db;
	char *error_message;


	int result = sqlite3_open(db_name, &db);

	if(result != SQLITE_OK)
	{


		fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        
        return 1;



	}

	char sql[150];
	snprintf(sql, sizeof(sql), "UPDATE sessions SET Active = %d WHERE session_id = %d;",0, session_id);

	//printf("%s\n", sql);


	result = sqlite3_exec(db, sql, 0, 0, &error_message);


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error updating session %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);

	}else
	{

		fprintf(stdout, "%d session updated successfully\n", session_id);
		sqlite3_close(db);
	}


	sqlite3_close(db);


	return 0;




}