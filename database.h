#define DATABASE_NAME "focus.db"

int database_init();
int callback(void *NotUsed, int argc, char **argv, 
                    char **azColName);
int read_all_groups();
