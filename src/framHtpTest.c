#include <stdio.h>
#include <string.h>
#include <linux/spi/spidev.h>
#include "../include/libfram.h"

#define SPEED_HZ		40000000	// 40 Mhz
#define SPI_DELAY 		0 			// 0 usecs
#define BITS_PER_WORD	8 			// 8 bits


int main(int argc, char *argv[]) {
	int size = 3;
	int fd;
	const char* device = SPE_DEV;
	uint8_t buffer[] = {'h','t','p','t','e','s','t'};
	uint8_t res_id[3] = {0};
	uint8_t res_id_string[7] = {0};
	uint8_t buffer_res[7] = {0};
	uint8_t del_buffer[FRAM_SIZE] = {0};
	uint8_t del_res[FRAM_SIZE] = {0};

	readIDFram(device, SPEED_HZ, SPI_MODE, 10, SPI_DELAY, BITS_PER_WORD, res_id, size);
	sprintf(res_id_string, "%02X%02X%02X", res_id[0], res_id[1], res_id[2]);

	// Write small buffer (buffer < 1024) to Fram device and read it
	fd = openAndConfigSpiDevice(device, SPEED_HZ, SPI_MODE);

	// Write small buffer (7 bytes) into FRAM
	writeToFramOpenedFile(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, 7, buffer);

	// Reading 7 Bytes from FRAM into buffer
	readOpenedFileFromFram(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, 7, buffer_res);

	// deleting FRAM (writing ZEROs)
	writeToFramOpenedFile(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, FRAM_SIZE, del_buffer);

	readOpenedFileFromFram(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, FRAM_SIZE, del_res);

	closeSpiDevice(fd);

	if(strcmp(FRAM_ID,res_id_string) != 0)
	{
		printf("Fail: Invalid FRAM ID: %s\n", res_id_string);
		return 0;
	}

	if(strcmp(buffer,buffer_res) != 0)
	{
		printf("Fail: read/write from FRAM failed\n");
		return 0;
	}

	if(strcmp(del_buffer,del_res) != 0)
	{
		printf("Fail: delete FRAM failed\n");
		return 0;
	}

	printf("Pass\n");
	return 0;
}
