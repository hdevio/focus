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

	struct focus_message *test_msg =malloc(sizeof(struct focus_message));

	test_msg->version = VERSION;

	test_msg->type = SUBCMD_SESSION;

	test_msg->option = SESSION_OPT_STOP;

	test_msg->packet_len = 1;

	test_msg->packet_terminate = PACKET_TERMINATED;


	char *group_name = "socials";
	char *time = "minutes";
	char *unit ="100";


	char data[163];

	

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










	return 0;
}