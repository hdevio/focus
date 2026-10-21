#include "database.h"
#include "sessions.h"
#include <time.h>
#include <stdio.h>
#include <sqlite3.h> 




int read_session(int group_id)
{	


	char *db_name = DATABASE_NAME;
	sqlite3 *db;
	char *error_message;
	sqlite3_stmt *statement;

	int result = sqlite3_open(db_name, &db);

	if(result != SQLITE_OK)
	{


		fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        sqlite3_close(db);
        
        return 1;



	}

	char *sql = "SELECT * FROM sessions WHERE group_id = ? and Active = ?;";

	result = sqlite3_prepare_v2(db, sql, -1, &statement, 0);

	if (result == SQLITE_OK) {
        
        sqlite3_bind_int(statement, 1, group_id);
        sqlite3_bind_int(statement, 2, 1);
    } else {
        
        fprintf(stderr, "Failed to execute statement: %s\n", sqlite3_errmsg(db));
    }
    
    int step = sqlite3_step(statement);

    if(step == SQLITE_ROW)
    {
    	return sqlite3_column_int(statement, 0);
    

    }

    sqlite3_finalize(statement);
    sqlite3_close(db);



}


int start_session(int group_id, time_t start_time, long expiration_time)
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

	//TODO: CHECK IF A SESSION IS ALREADY ACTIVE FOR THE GROUP ID

	char sql[150];
	snprintf(sql, sizeof(sql), "INSERT INTO sessions (group_id, start_time, expiration_time) VALUES(%d, %ld, %ld);", group_id, start_time, expiration_time);


	result = sqlite3_exec(db, sql, 0, 0, &error_message);


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error creating session %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);

	}else
	{	//sqlite3 docs mention this function returns as int64, so probably need to set this as long long?
		int session_id = sqlite3_last_insert_rowid(db);
		//fprintf(stdout, "%d session created successfully\n", group_id);
		sqlite3_close(db);
		return session_id;
	}


	sqlite3_close(db);


	return 0;




}

