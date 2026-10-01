#include <sqlite3.h>
#include <sys/stat.h>
#include <stdio.h>
#include "database.h"



int database_init()
{

	char *db_name = DATABASE_NAME;
	sqlite3 *db;
	char *error_message;
	struct stat buffer;


	if(stat(db_name, &buffer ) == -1)
	{

		
		int result = sqlite3_open(db_name, &db);

		if(result != SQLITE_OK)
		{

			fprintf(stderr, "Cannot open database: %s\n", sqlite3_errmsg(db));
        	sqlite3_close(db);
        
        	return 1;


		}

		//printf("DATABASE CREATE\n" );

		char *sql = "CREATE TABLE groups (group_Id INTEGER PRIMARY KEY AUTOINCREMENT, group_name VARCHAR(150) not null UNIQUE );"
					"CREATE TABLE group_urls (group_url_Id INTEGER PRIMARY KEY AUTOINCREMENT, url VARCHAR(350) not null, group_Id INT not null );"
					"PRAGMA journal_mode=WAL;";

	

		result = sqlite3_exec(db, sql, 0, 0, &error_message );

		if(result != SQLITE_OK)
		{

			fprintf(stderr, "Error creating tables: %s\n", error_message);
			sqlite3_free(error_message);
			sqlite3_close(db);


			return 1;


		}


		sqlite3_close(db);


	}



	return 0;
}



int db_results(void *data, int column_count, char **row_value, 
                    char **column_name) {
   
    
    for (int i = 0; i < column_count; i++) {

        printf("%s = %s\n", column_name[i], row_value[i] ? row_value[i] : "NULL");
        //printf("|  %s\n| %s  ", column_name[i], row_value[i]);
        
    }
    
    printf("\n");
    
    return 0;
}



int read_all_groups()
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

	char *sql = "SELECT * FROM groups;";


	printf("***********************\n");
	printf("*       GROUPS        *\n");
	printf("***********************\n");

	result = sqlite3_exec(db, sql, db_results,0, &error_message );


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error returning results %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);


		return 1;


	}

	sqlite3_close(db);


	return 0;



}

//TODO: refactor these functions to be able to receive a table name. The operations will be more or less identical
//when working with a domain.
//
int read_group(char *group_name)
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

	char *sql = "SELECT * FROM groups WHERE group_name = ?;";

	result = sqlite3_prepare_v2(db, sql, -1, &statement, 0);

	if (result == SQLITE_OK) {
        
        sqlite3_bind_text(statement, 1, group_name, -1, SQLITE_TRANSIENT);
    } else {
        
        fprintf(stderr, "Failed to execute statement: %s\n", sqlite3_errmsg(db));
    }
    
    int step = sqlite3_step(statement);

	//I'm only interested whether the group name is already in the table and if it is,
	//all I need is the id. I can then use the id to check if there's a result or not
	//for the INSERT(add) step. It can also be used for the UPDATE(edit) and DELETE(remove) steps.
	//
	//I think a struct would be overkill at this stage.
    if(step == SQLITE_ROW)
    {
    	return sqlite3_column_int(statement, 0);
    

    }

    sqlite3_finalize(statement);
    sqlite3_close(db);



}


int add_group(char *group_name)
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
	snprintf(sql, sizeof(sql), "INSERT INTO groups (group_name) VALUES('%s');", group_name);


	result = sqlite3_exec(db, sql, 0, 0, &error_message);


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error creating group %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);

	}else
	{

		fprintf(stdout, "%s group created successfully\n", group_name);
		sqlite3_close(db);

	}


	sqlite3_close(db);


	return 0;




}

int edit_group(int group_id, char *new_group_name)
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
	snprintf(sql, sizeof(sql), "UPDATE groups SET group_name = '%s' WHERE group_Id = %d;",new_group_name, group_id);

	//printf("%s\n", sql);


	result = sqlite3_exec(db, sql, 0, 0, &error_message);


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error updating group %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);

	}else
	{

		fprintf(stdout, "%s group updated successfully\n", new_group_name);
		sqlite3_close(db);
	}


	sqlite3_close(db);


	return 0;




}

int remove_group(int group_id)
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
	snprintf(sql, sizeof(sql), "DELETE FROM groups WHERE group_Id = %d;",group_id);

	//printf("%s\n", sql);


	result = sqlite3_exec(db, sql, 0, 0, &error_message);


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error deleting group %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);

	}else
	{

		fprintf(stdout, "group deleted successfully\n");
		sqlite3_close(db);
	}


	sqlite3_close(db);


	return 0;




}
