#include <sys/un.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include "protocol.h"


int main()
{
	int socket_fd, client_fd;
	struct sockaddr_un addr;
	ssize_t bytes;
	uint8_t buffer[MAX_PACKET_SIZE];



	socket_fd = socket(AF_UNIX, SOCK_STREAM, 0);
	if( socket_fd == -1)
	{

		printf("error obtaining socket");
		exit(-1);


	}

	if(remove(SOCK_PATH) && errno != ENOENT)
	{
		printf("error removing path");
		exit(-1);

	}

	memset(&addr, 0, sizeof(struct sockaddr_un));
	addr.sun_family = AF_UNIX;
	strncpy(addr.sun_path, SOCK_PATH, sizeof(addr.sun_path) -1);

	if(bind(socket_fd, (struct sockaddr *)&addr , sizeof(struct sockaddr_un)) == -1)
	{

		printf("Error binding socket");
		exit(-1);

	}

	if(listen(socket_fd, 3) == -1)
	{

		printf("error listening for socket");
		exit(-1);


	}

	client_fd = accept(socket_fd, NULL, NULL);


	//Main loop

	while(1)
	{

		read(client_fd, buffer, sizeof(buffer));

		break;



	}


	//handle message

	struct focus_message *my_msg = malloc(sizeof(struct focus_message));

	deserializer(buffer, my_msg);


	printf("Protocol v: %d\n", my_msg->version);
	printf("type: %d\n", my_msg->type);

	printf("option: %d\n", my_msg->option);

	printf("packet len: %d\n", my_msg->packet_len);



	for (int i = 0; i < my_msg->data_len; ++i)
	{
			
		printf("data:%d %c\n", i, my_msg->data[i]);




	}

	printf("data len: %d\n", my_msg->data_len);


	free(my_msg);


	








// for (unsigned k = 0; k < sizeof(buffer); k++)
// {
//     if (k % 0x10 == 0)
//         printf("\n%04x", k);
//     if (k % 0x4 == 0)
//         printf(" ");
//     printf(" %02x", buffer[k] & 0xff);
// }








	return 0;
}
