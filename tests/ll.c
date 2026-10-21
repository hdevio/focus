#include "../ipc/linked-list.c"
#include <stdlib.h>
#include <stdio.h>




int main()
{
	

	Linked_List *my_list = linked_list_init();

	prepend(my_list, 1, 1);

	prepend(my_list, 3, 27);

	prepend(my_list, 8, 32);

	prepend(my_list, 10, 40);

	prepend(my_list, 12, 44);

	prepend(my_list, 14, 46);

	print_list(my_list);

	int fd = 8;

	// if(fd == search_by_fd(my_list, fd))
	// {

	// 	printf("file d found\n");


	// }else{


	// 	printf("not found\n");
	// }

	remove_by_fd(my_list, 8);
	//remove_first(my_list);


	print_list(my_list);
	int session_id = search_by_session_id(my_list, 12);
	printf("session id: %d", session_id);






	return 0;
}