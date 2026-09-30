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

		char *sql = "CREATE TABLE groups (group_Id INTEGER PRIMARY KEY AUTOINCREMENT, group_name VARCHAR(150) not null );"
					"CREATE TABLE group_urls (group_url_Id INTEGER PRIMARY KEY AUTOINCREMENT, url VARCHAR(350) not null, group_Id INT not null );";

	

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

		fprintf(stderr, "Error creating tables: %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);


		return 1;


	}

	sqlite3_close(db);


	return 0;



}