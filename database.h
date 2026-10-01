#define DATABASE_NAME "focus.db"

int database_init();
int db_results(void *data, int column_count, char **row_value, 
                    char **column_name);
int read_all_groups();
int read_group(char *group_name);
int add_group(char *group_name);
int edit_group(int group_id, char *new_group_name);
int remove_group(int group_id);



