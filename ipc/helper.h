#include "linked-list.h"
#include <sys/epoll.h>


int convert_time_to_seconds_int(char *time_unit, int time_value);
int update_session(int session_id);
int active_sessions(void *data, int column_count, char **row_value, 
                    char **column_name);
int get_sessions(Linked_List *ll, int *epollfd, struct epoll_event *ev);

