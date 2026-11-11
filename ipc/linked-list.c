#include "linked-list.h"
#include <stdlib.h>
#include <stdio.h>


typedef struct _Node
{
	int fd;
	int session_id;
	int duration;
	Node *next;

}Node;


typedef struct _Linked_List
{
	Node *head;
	int length;



} Linked_List;



Linked_List* linked_list_init()
{

	Linked_List *ll = malloc(sizeof(Linked_List));

	if(ll == NULL)
	{


		return NULL;
	}

	ll->head = NULL;
	ll->length = 0;


	return ll;


}


Node* create_node(int fd, int session_id, int duration)
{

	Node *new_node = malloc(sizeof(Node));

	if(new_node == NULL)
	{

		return NULL;

	}

	new_node->fd = fd;
	new_node->session_id = session_id;
	new_node->duration = duration;
	new_node->next = NULL;


	return new_node;

}


int prepend(Linked_List *ll, int fd, int session_id, int duration)
{

	Node *new_node = create_node(fd, session_id, duration);

	if(new_node == NULL)
	{

		return -1;

	};

	new_node->next = ll->head;
	ll->head = new_node;
	ll->length++;




	return 0;
}

void print_list(Linked_List *ll)
{

	Node *temp = ll->head;

	if (ll->length == 0)
	{
		printf("List is empty\n");

		return;
	}

	while(temp != NULL)
	{

		printf("\nNode{fd: %d, session_id: %d, duration: %d }\n", temp->fd, temp->session_id, temp->duration);
		printf(" |\n");
		printf(" |\n");
		printf(" |\n");
		printf(" V");

		temp = temp->next;

	}
	printf("\n");
	printf("END OF LIST\n");

}


//This search functions could be one function that returns the node and 
// the event.data.ptr could use the node instead of .fd
int search_by_fd(Linked_List *ll, int fd)
{

	Node *temp = ll->head;

	if (ll->length == 0)
	{
		printf("List is empty");

		return 0;
	}


	while(temp != NULL)
	{

		if(temp->fd == fd)
		{

			
			return temp->fd;

		}
		temp = temp->next;

	}



	return -1;




}

int search_by_session_id(Linked_List *ll, int fd)
{

	Node *temp = ll->head;

	if (ll->length == 0)
	{
		printf("List is empty");

		return 0;
	}


	while(temp != NULL)
	{

		if(temp->fd == fd)
		{

			return temp->session_id;

		}
		temp = temp->next;

	}



	return -1;




}

int remove_first(Linked_List *ll)
{


	if(ll->length == 0)
	{

		printf("list empty\n");
		return 0;

	}


	Node *temp = ll->head;
	ll->head = temp->next;
	ll->length--;
	free(temp);

	return 0;


}


int remove_by_fd(Linked_List *ll, int fd)
{

	if (ll->length == 0)
	{
		printf("List is empty");

		return 0;
	}


	if(ll->head->fd == fd)
	{

		 
		return remove_first(ll);


	}

	Node *temp = ll->head;
	Node *prev = NULL;

	while(temp != NULL)
	{

		if(temp->fd == fd)
		{

			prev->next = temp->next;
			free(temp);
			ll->length--;
			return 0;

		}
		prev = temp;
		temp = temp->next;

	}




	return -1;
}

// int search_by_index(Linked_List *ll, int index, Node *result)
// {


// 	if(index < 0 || index > ll->length)
// 	{
// 		printf("Index out of bounds\n");
// 		exit(-1);
// 	}


// 	Node *current = ll->head;
// 	int index_count = 0;

// 	while(current != NULL)
// 	{

// 		if(index == index_count)
// 		{


// 			return current;

// 		}
// 		current = current->next;
// 		index_count++;



// 	}






// }