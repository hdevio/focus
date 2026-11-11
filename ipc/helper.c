#include "database.h"
#include "helper.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sqlite3.h> 
#include "linked-list.h"
#include <sys/epoll.h>
#include <sys/timerfd.h>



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


int get_sessions(Linked_List *ll, int *epollfd, struct epoll_event *ev)
{


	char *db_name = DATABASE_NAME;
	sqlite3 *db;
	char *error_message;
	sqlite3_stmt *statement;
	sqlite3_stmt *count_statement;
	int row_count;
	

	int result = sqlite3_open(db_name, &db);

	if(result != SQLITE_OK)
	{


		fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        
        return 1;



	}

	//update expired sessions

	char *sql_update = "update sessions set active = 0 where unixepoch() >= expiration_time and active = 1";
	


	result = sqlite3_exec(db, sql_update, 0, 0, &error_message);


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error updating session %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);
		exit(-1);

	}



	//select active session count

	char *sql_count = "select count(*) from sessions where active = ?;";

	result = sqlite3_prepare_v2(db, sql_count, -1, &count_statement, 0);

	if (result == SQLITE_OK) {
        
        sqlite3_bind_int(count_statement, 1, 1);
        
    } else {
        
        fprintf(stderr, "Failed to execute statement: %s\n", sqlite3_errmsg(db));
    }


    int result_count = sqlite3_step(count_statement);

    if(result_count == SQLITE_ROW)
    {

    	row_count = sqlite3_column_int(count_statement, 0);


    }
  

	//Select session id rows

	char *sql = "select session_id, expiration_time - unixepoch() as duration from sessions where active = ?;";

	result = sqlite3_prepare_v2(db, sql, -1, &statement, 0);

	if (result == SQLITE_OK) {
        
        sqlite3_bind_int(statement, 1, 1);
        
    } else {
        
        fprintf(stderr, "Failed to execute statement: %s\n", sqlite3_errmsg(db));
    }
    
    
    int index_count = 0;

    while(sqlite3_step(statement) == SQLITE_ROW && index_count < row_count)
    {


    	struct itimerspec tpc_t;
		int rebuilt_tfd = timerfd_create(CLOCK_MONOTONIC, 0);


		tpc_t.it_value.tv_sec = sqlite3_column_int(statement, 1);
		tpc_t.it_value.tv_nsec = 0;
		tpc_t.it_interval.tv_sec = 0;
		tpc_t.it_interval.tv_nsec = 0;

		timerfd_settime(rebuilt_tfd, 0, &tpc_t, NULL);

					
	    ev->events = EPOLLIN;
	    ev->data.fd = rebuilt_tfd;

	    if(epoll_ctl(*epollfd, EPOLL_CTL_ADD, rebuilt_tfd, ev) == -1)
		{

			printf("epoll etl error");
			exit(-1);

		}
		

		prepend(ll, rebuilt_tfd, sqlite3_column_int(statement, 0), sqlite3_column_int(statement, 1));

    	index_count++;
    	



    }




    sqlite3_finalize(statement);
    sqlite3_close(db);




}
