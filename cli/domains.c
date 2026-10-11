#include "database.h"
#include <stdio.h>
#include <sqlite3.h> 


int read_all_group_domains(int group_id)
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

	snprintf(sql, sizeof(sql), "SELECT group_url_Id, url FROM group_urls WHERE group_id = %d;", group_id);

	// char *sql = "SELECT group_url_Id, url FROM group_urls WHERE group_id = ;";


	printf("***********************\n");
	printf("*       URLS        *\n");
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


int read_group_domain(char *domain_name, int group_id)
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

	char *sql = "SELECT * FROM group_urls WHERE group_id = ? AND url = ?;";

	result = sqlite3_prepare_v2(db, sql, -1, &statement, 0);

	if (result == SQLITE_OK) {
        
        sqlite3_bind_int(statement, 1, group_id);
        sqlite3_bind_text(statement, 2, domain_name, -1, SQLITE_TRANSIENT);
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

int add_domain(char *domain_name, int group_id)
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
	snprintf(sql, sizeof(sql), "INSERT INTO group_urls (url, group_id) VALUES('%s', %d);", domain_name, group_id);


	result = sqlite3_exec(db, sql, 0, 0, &error_message);


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error creating group %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);

	}else
	{

		fprintf(stdout, "%s added successfully to group\n", domain_name);
		sqlite3_close(db);

	}


	sqlite3_close(db);


	return 0;




}


int remove_domain(int group_url_id)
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
	snprintf(sql, sizeof(sql), "DELETE FROM group_urls WHERE group_url_Id = %d;",group_url_id);

	//printf("%s\n", sql);


	result = sqlite3_exec(db, sql, 0, 0, &error_message);


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error deleting domain %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);

	}else
	{

		fprintf(stdout, "domain deleted from group successfully\n");
		sqlite3_close(db);
	}


	sqlite3_close(db);


	return 0;




}

int edit_domain(int group_url_id, char *new_url)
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
	snprintf(sql, sizeof(sql), "UPDATE group_urls SET url = '%s' WHERE group_url_Id = %d;",new_url, group_url_id);

	//printf("%s\n", sql);


	result = sqlite3_exec(db, sql, 0, 0, &error_message);


	if(result != SQLITE_OK)
	{

		fprintf(stderr, "Error updating group %s\n", error_message);
		sqlite3_free(error_message);
		sqlite3_close(db);

	}else
	{

		fprintf(stdout, "%s domain updated successfully\n", new_url);
		sqlite3_close(db);
	}


	sqlite3_close(db);


	return 0;




}