#include <stdint.h>

#define SOCK_PATH "/tmp/us_xfr"

typedef uint8_t subcommand_type;
typedef uint8_t message_option;

//version of the protocol
#define VERSION 1

//Subcommand type 
#define SUBCMD_SESSION 0x01

///options
#define SESSION_OPT_START 0x01
#define SESSION_OPT_STOP 0x02

//packet terminate
#define PACKET_TERMINATED 0xFE

//
#define MIN_PACKET_SIZE 5
#define MAX_PACKET_SIZE 169


/*	
									   	
	-------------------------------------------------------------------------
	|	   |       |	   |	   |                                |       |
	|  V   |   T   |   O   |  L    |     Variable Payload           |  PT   |
	|      |       |       |       |                                |       |
	-------------------------------------------------------------------------
			      4 byte header        bytes up to 163 bytes        1 byte



	
	--------------------------------------------------------------------------------
	|	   |       |	   |	   |        |                              |	   |
	|  V   |   T   |   O   |  L    |   DL   |        Variable Payload      |   PT  |
	|      |       |       |       |        |                              |       |
	--------------------------------------------------------------------------------
			      5 byte header                 bytes up to 163 bytes        1 byte
	


	The variable payload is structured as follows:
	
	



*/


struct focus_message
{
	int version;
	subcommand_type type;
	message_option option;
	int data_len;
	int packet_len;
	char *data;
	uint8_t packet_terminate; 
};


void serializer(uint8_t buffer[MAX_PACKET_SIZE], struct focus_message *message);
void deserializer(uint8_t buffer[MAX_PACKET_SIZE], struct focus_message *message);
