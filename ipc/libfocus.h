#include <stdint.h>

#define SOCK_PATH "/tmp/us_xfr"

#define VERSION 1

typedef uint8_t subcommand_type;
typedef uint8_t message_option;

//Subcommand type 
#define SUBCMD_SESSION 0x01

///options
#define SESSION_OPT_START 0x01
#define SESSION_OPT_STOP 0x02


// struct BlockData
// {
// 	char *group_name;
// 	char *time_unit;
// 	int time_value;



// };




// struct focus_message
// {
// 	int version;
// 	subcommand_type type;
// 	message_option option;
// 	int packet_len;
// 	struct BlockData block_data;


// };



struct focus_message
{
	int version;
	subcommand_type type;
	message_option option;
	int packet_len;
	char *data;


};
