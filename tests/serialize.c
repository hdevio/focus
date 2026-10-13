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

	

	serializer(buffer, test_msg);


	printf("Protocol v: %d\n", buffer[0]);
	printf("type: %d\n", buffer[1]);
	printf("option: %d\n", buffer[2]);











	return 0;
}