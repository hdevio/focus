#include "../ipc/linked-list.c"
#include <stdlib.h>
#include <stdio.h>




int main()
{
	

	Linked_List *my_list = linked_list_init();

	prepend(my_list, 1, 1);

	prepend(my_list, 3, 27);

	print_list(my_list);






	return 0;
}