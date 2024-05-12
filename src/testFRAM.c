#include <stdio.h>
#include <linux/spi/spidev.h>
#include "../include/libfram.h"

#define SPEED_HZ		40000000	// 40 Mhz
#define SPI_DELAY 		0 			// 0 usecs
#define BITS_PER_WORD	8 			// 8 bits


int main(int argc, char *argv[]) {
	int size = 3;
	int fd;
	uint8_t res_id[3] = {0};
	uint8_t rdsr = 0;	
	const char* device = "/dev/spidev1.0";
	uint8_t buffer[] = {'a','b','c','d','e','f'};
	uint8_t buffer_res[PAGE_SIZE] = {0};
	uint8_t big_buffer[FRAM_SIZE] = {0};
	uint8_t del_buffer[FRAM_SIZE] = {0};
	uint8_t big_buffer_res[FRAM_SIZE] = {0};

	readIDFram(device, SPEED_HZ, SPI_MODE, 10, SPI_DELAY, BITS_PER_WORD, res_id, size);
	printf("Manufacturer ID: 0x%02X\n", res_id[0]);
	printf("Memory Type: 0x%02X\n", res_id[1]);
	printf("Memory Capacity: 0x%02X\n", res_id[2]);

	rdsr = 0;
	readStatusRegister(device, SPEED_HZ, SPI_MODE, 2, SPI_DELAY, BITS_PER_WORD, &rdsr);
	printf("The value of status register is: 0x%02X\n", rdsr);

	// Write small buffer (buffer < 1024) to Fram device and read it
	fd = openAndConfigSpiDevice(device, SPEED_HZ, SPI_MODE);

	printf("Write small buffer (6 bytes) into FRAM\n");
	writeToFramOpenedFile(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, 6, buffer);

	printf("Reading 6 Bytes from FRAM into buffer and print it\n");
	readOpenedFileFromFram(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, 6, buffer_res);
	for (int i=0; i<6; i++) {
		printf("The char is:%c\t",buffer_res[i]);
	}
	printf("\n");
	closeSpiDevice(fd);

	// Write big buffer (buffer size is FRAM size) to Fram device and read it
	fd = openAndConfigSpiDevice(device, SPEED_HZ, SPI_MODE);
	char c = '1';
	int counter = 0;
	for (int i=0; i<FRAM_SIZE; i++){
		if(c > '8')
		{
			c='1';
		}
		if (c == '8')
		{
			counter++;
		}
		big_buffer[i]=c;
		c++;
	}
	printf("\nbuffer created with chars: 1-8\t %d times\n", counter);
	counter=0;

	printf("\nWrite %d Bytes buffer to FRAM\n", FRAM_SIZE);
	writeToFramOpenedFile(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, FRAM_SIZE, big_buffer);

	printf("\nRead %d Bytes from FRAM into myfile.bin\n",FRAM_SIZE);
	// readFromFram(device, "myfile.bin", SPEED_HZ, SPI_MODE, SPI_DELAY, BITS_PER_WORD, FRAM_SIZE);
	fastReadFromFram(device, "myfile.bin", SPEED_HZ, SPI_MODE, SPI_DELAY, BITS_PER_WORD, FRAM_SIZE);

	printf("\ndeleting FRAM (writing ZEROs)\n");
	writeToFramOpenedFile(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, FRAM_SIZE, del_buffer);

	printf("\nReading first and last 8 bytes to check FRAM is deleted\n");
	readOpenedFileFromFram(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, FRAM_SIZE, big_buffer_res);
	for (int i=0; i<8; i++) {
		printf("%d: char: %c\t",i,big_buffer_res[i]);
	}
	printf("\n");

	for (int i=FRAM_SIZE-8; i<FRAM_SIZE; i++) {
		printf("%d: char: %c\t",i,big_buffer_res[i]);
	}
	printf("\n");

	printf("\nWrite %d Bytes from myfile.bin to FRAM\n", FRAM_SIZE);
	writeToFram(device, "myfile.bin", SPEED_HZ, SPI_MODE, SPI_DELAY, BITS_PER_WORD);

	printf("\nRead %d Bytes from FRAM into buffer and print it\n", FRAM_SIZE);
	readOpenedFileFromFram(fd, SPEED_HZ, SPI_DELAY, BITS_PER_WORD, FRAM_SIZE, big_buffer_res);
	for (int i=0; i<FRAM_SIZE; i++) {
		printf("%d: char: %c\t",i,big_buffer_res[i]);
		if (big_buffer_res[i] == '8')
		{
			// skipping 4096 Bytes each time (To avoid massive printing of the whole received buffer)
			i+=0x1000;
			counter+=512;
			printf("\n");
		}
	}
	printf("\nbuffer received with chars: 1-8\t %d times\n", counter);

	closeSpiDevice(fd);

	return 0;
}
