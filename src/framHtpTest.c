#include <include/libfram.h>


int main(int argc, char *argv[]) {
	struct spi_params prms = {
		.mode = SPI_MODE,
		.speed = SPEED_HZ,
		.delay = SPI_DELAY,
		.bits = BITS_PER_WORD,
	};

	int fd;
	const char* device = SPE_DEV;
	uint8_t buffer[] = {'h','t','p','t','e','s','t'};
	uint8_t res_id[3] = {0};
	uint8_t res_id_string[7] = {0};
	uint8_t buffer_res[7] = {0};
	uint8_t del_buffer[FRAM_SIZE] = {0};
	uint8_t del_res[FRAM_SIZE] = {0};
	uint32_t addr = 0;

	readIDFram(device, res_id, &prms);
	sprintf(res_id_string, "%02X%02X%02X", res_id[0], res_id[1], res_id[2]);

	// Write small buffer (buffer < 1024) to Fram device and read it
	fd = openAndConfigSpiDevice(device, &prms);

	// Write small buffer (7 bytes) into FRAM
	writeToFramOpenedFile(fd, addr, 7, buffer, &prms);

	// Reading 7 Bytes from FRAM into buffer
	readOpenedFileFromFram(fd, addr, 7, buffer_res, &prms);

	// deleting FRAM (writing ZEROs)
	writeToFramOpenedFile(fd, addr, FRAM_SIZE, del_buffer, &prms);

	readOpenedFileFromFram(fd, addr, FRAM_SIZE, del_res, &prms);

	closeSpiDevice(fd);

	if(strcmp(FRAM_ID,res_id_string) != 0)
	{
		printf("Fail: Invalid FRAM ID: %s\n", res_id_string);
		return 1;
	}

	if(strcmp(buffer,buffer_res) != 0)
	{
		printf("Fail: read/write from FRAM failed\n");
		return 1;
	}

	if(strcmp(del_buffer,del_res) != 0)
	{
		printf("Fail: delete FRAM failed\n");
		return 1;
	}

	printf("Pass\n");
	return 0;
}
