#include <sys/un.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include "libfocus.h"


int main()
{
	int socket_fd, client_fd;
	struct sockaddr_un addr;
	ssize_t bytes;
	//char buffer[100];
	uint8_t buffer[19];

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

	struct focus_message my_msg;





	while(1)
	{

		read(client_fd, buffer, sizeof(buffer));

		break;



	}


	if(buffer[0] != VERSION)
	{

		printf("VERSION error\n");
		exit(-1);



	}

	my_msg.version = buffer[0];


	if(buffer[1] != SUBCMD_SESSION)
	{


		printf("SUBCMD error\n");
		exit(-1);

	}

	my_msg.type = buffer[1];

	if(buffer[2] > 0x02)
	{

		printf("Option error\n");
		exit(-1);


	}




	my_msg.option = buffer[2];

	my_msg.packet_len =  buffer[3]; 


	
	int data_len = 0;


	for(int i = 4; i < my_msg.packet_len; i++)
	{	

		//need to then do an inner loop to assign the elements to the data pointer in 
		//the struct
		// printf("Outer loop: %d\n", i);


		

		if(buffer[i] == '\0')
		{
			break;

		}
		data_len += 1;



	}




	my_msg.data = malloc(sizeof(char) * data_len);



	for(int i = 4, j = 0; j < data_len; i++, j++)
	{	

		
		my_msg.data[j] = buffer[i];

		
		// if(buffer[i] == '|')
		// {
		// 	// _offset++;
		// 	// j = 0;
		// 	break;

		// }else{


		// 	my_msg.block_data.group_name[j] = buffer[i];


		// }

	



	}


	



	

	// my_msg.data[0] = buffer[4];
	// my_msg.data[1] = buffer[5];

	printf("Protocol v: %d\n", my_msg.version);
	printf("type: %d\n", my_msg.type);

	printf("option: %d\n", my_msg.option);

	printf("packet len: %d\n", my_msg.packet_len);



	for (int i = 0; i < data_len; ++i)
	{
			
		printf("data element:%d %c\n", i, my_msg.data[i]);




	}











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
