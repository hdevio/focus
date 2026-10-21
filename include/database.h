#ifndef DATABASE_NAME
#define DATABASE_NAME "focus.db"
#endif
int database_init();
int db_results(void *data, int column_count, char **row_value, 
                    char **column_name);


