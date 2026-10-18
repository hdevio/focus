#include <sys/un.h>
#include <sys/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>
#include "../ipc/serializer.c"



int main()
{


	uint8_t buffer[MAX_PACKET_SIZE];
	//uint8_t buffer_2[MAX_PACKET_SIZE];

	struct focus_message *test_msg = malloc(sizeof(struct focus_message));
	struct focus_message *test_msg_2 = malloc(sizeof(struct focus_message));

	test_msg->version = VERSION;

	test_msg->type = SUBCMD_SESSION;

	test_msg->option = SESSION_OPT_STOP;

	test_msg->packet_len = 1;

	test_msg->packet_terminate = PACKET_TERMINATED;


	char *group_name = "gaming";
	char *time = "minutes";
	char *unit ="1000";


	//char data[163];
	char data[MAX_PACKET_SIZE - MIN_PACKET_SIZE];

	

	snprintf(data, sizeof(data), "%s|%s|%s", group_name, time, unit );



	test_msg->data = data;

	serializer(buffer, test_msg);

	printf("--HEADER--\n");
	printf("Protocol v: %d\n", buffer[0]);
	printf("type: %d\n", buffer[1]);
	printf("option: %d\n", buffer[2]);
	printf("PACKET LEN: %d\n", buffer[3]);
	printf("data len: %d\n", buffer[4]);

	printf("--PAYLOAD--\n");
	for (int i = MIN_PACKET_SIZE, j = 0; i < buffer[4] + MIN_PACKET_SIZE; ++i, j++)
	{
			
		printf("data:%d %c\n", j, buffer[i]);




	}

	
	printf("Packet terminate: %d\n", buffer[buffer[3]]  );



	deserializer(buffer, test_msg_2);

	printf("--STRUCT--\n");
	printf("Protocol v: %d\n", test_msg_2->version);
	printf("type: %d\n", test_msg_2->type);
	printf("option: %d\n", test_msg_2->option);
	printf("PACKET LEN: %d\n", test_msg_2->packet_len);
	printf("data len: %d\n", test_msg_2->data_len);
	printf("--DATA ARRAY--\n");
	for (int j = 0; j < test_msg_2->data_len; j++)
	{
			
		printf("data:%d %c\n", j, test_msg_2->data[j]);




	}
	printf("packet terminate: %d\n", test_msg_2->packet_terminate);





	free(test_msg);
	free(test_msg_2);



	return 0;
}