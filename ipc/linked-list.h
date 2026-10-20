typedef struct _Node Node;
typedef struct _Linked_List Linked_List;


Linked_List* linked_list_init();
Node* create_node(int fd, int session_id);
int prepend(Linked_List *ll, int fd, int session_id);
void print_list(Linked_List *ll);