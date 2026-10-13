#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "protocol.h"


void deserializer(uint8_t buffer[MAX_PACKET_SIZE], struct focus_message *message)
{

	//TODO: the validation needs to be more robust and can be improved. Type and option need to look up to an
	//array to check valid types and options.
	//Also need to improve the validation of the packet and data lengths, to make sure a length isn't passed
	//outside of the max packet size.
	//
	//This basic structure should be okay for now though. I only need a basic structure to communicate with the
	//cli client and the web browser. 
	if(buffer[0] != VERSION)
	{

		printf("VERSION error\n");
		exit(-1);



	}

	message->version = buffer[0];


	if(buffer[1] != SUBCMD_SESSION)
	{


		printf("SUBCMD error\n");
		exit(-1);

	}

	message->type = buffer[1];


	if(message->type == SUBCMD_SESSION)
	{
		

		if(buffer[2] > 0x02)
		{

			printf("Option error\n");
			exit(-1);


		}
		message->option = buffer[2];


	}

	

	message->packet_len = buffer[3]; 

	

	message->data_len = 0;


	for(int i = MIN_PACKET_SIZE; i < message->packet_len; i++)
	{	



		if(buffer[i] == PACKET_TERMINATED)
		{
			break;

		}
		message->data_len += 1;



	}




	message->data = malloc(sizeof(char) * message->data_len);



	for(int i = MIN_PACKET_SIZE, j = 0; j < message->data_len; i++, j++)
	{	

		
		message->data[j] = buffer[i];

		

	
	}





	return;





}


void serializer(uint8_t buffer[MAX_PACKET_SIZE], struct focus_message *message)
{

	if(message->version != VERSION)
	{

		printf("VERSION error\n");
		exit(-1);



	}

	buffer[0] = message->version;



	if(message->type != SUBCMD_SESSION)
	{


		printf("SUBCMD error\n");
		exit(-1);

	}

	buffer[1] = message->type;


	if(buffer[1] == SUBCMD_SESSION)
	{
		

		if(message->option > 0x02)
		{

			printf("Option error\n");
			exit(-1);


		}
		buffer[2] = message->option;


	}

	//TODO: Add to check packet length


	buffer[3] = message->packet_len;

	





	return;
}