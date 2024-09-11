#include <include/libfram.h>


#define MAX_COMMAND_LENGTH 100
#define MAX_COMMAND_RESULT_LENGTH 20

enum opcode {
	DSSWRITE = 0,
	DSSREAD
};

int main(int argc, char *argv[]) {
	struct spi_params prms = {
		.mode = SPI_MODE,
		.speed = SPEED_HZ,
		.delay = SPI_DELAY,
		.bits = BITS_PER_WORD,
	};

	uint32_t addr = 0;
	const char* device = SPE_DEV;
	const char* operation = argv[1];
	int scenrio = -1;
	char command[MAX_COMMAND_LENGTH] = {0};
	char res[MAX_COMMAND_RESULT_LENGTH] = {0};
	FILE* pipe = NULL;


	if(strcmp(operation,"WRITE") == 0)
		scenrio = 0;
	else if(strcmp(operation,"READ") == 0)
		scenrio = 1;

	switch(scenrio) {
		case DSSWRITE:
			writeToFram(device, "kek.dss", addr, FRAM_SIZE, &prms);
			break;
		case DSSREAD:
			readFromFram(device, "kek.dss.DssInfo", addr, 64, &prms);

			snprintf(command,sizeof(command),"decode_dss_descriptor -if kek.dss.DssInfo -fn cl");
			system(command);
			
			pipe = popen(command,"r");
    		if(NULL != pipe) {
      			uint16_t bytes_read = fread(res, sizeof(char), MAX_COMMAND_RESULT_LENGTH -1, pipe);
       			res[bytes_read] = '\0';
       			pclose(pipe);
    		}
			
			readFromFram(device, "kek.dss", addr, 64 + atoi(res), &prms);
			
			snprintf(command,sizeof(command),"dd if=kek.dss of=kek bs=1 count=\"%d\" skip=64",atoi(res));
			system(command);
				
			break;
		default:
			fprintf(stderr,"ERR: insert wrong operation argument %s, ERRNO: %s\n",device ,strerror(errno));
	}
	
	return 0;
}
