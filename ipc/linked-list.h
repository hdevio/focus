typedef struct _Node Node;
typedef struct _Linked_List Linked_List;


Linked_List* linked_list_init();
Node* create_node(int fd, int session_id, int duration);
int prepend(Linked_List *ll, int fd, int session_id, int duration);
void print_list(Linked_List *ll);
int search_by_fd(Linked_List *ll, int fd);
int search_by_session_id(Linked_List *ll, int session_id);
int remove_first(Linked_List *ll);
int remove_by_fd(Linked_List *ll, int fd);