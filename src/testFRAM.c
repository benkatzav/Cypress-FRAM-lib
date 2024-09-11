#include <include/libfram.h>


int main(int argc, char *argv[]) {
	struct spi_params prms = {
		.mode = SPI_MODE,
		.speed = SPEED_HZ,
		.delay = SPI_DELAY,
		.bits = BITS_PER_WORD,
	};

	int fd;
	uint8_t res_id[3] = {0};
	uint8_t rdsr = 0;	
	const char* device = SPE_DEV;
	uint8_t buffer[] = {'a','b','c','d','e','f'};
	uint8_t buffer_res[PAGE_SIZE] = {0};
	uint8_t big_buffer[FRAM_SIZE] = {0};
	uint8_t del_buffer[FRAM_SIZE] = {0};
	uint8_t big_buffer_res[FRAM_SIZE] = {0};
	uint32_t addr = 0x1000;

	readIDFram(device, res_id, &prms);
	printf("Manufacturer ID: 0x%02X\n", res_id[0]);
	printf("Memory Type: 0x%02X\n", res_id[1]);
	printf("Memory Capacity: 0x%02X\n", res_id[2]);

	readStatusRegister(device, &rdsr, &prms);
	printf("The value of status register is: 0x%02X\n", rdsr);

	// Write small buffer (buffer < 1024) to Fram device and read it
	fd = openAndConfigSpiDevice(device, &prms);

	printf("Write small buffer (6 bytes - a,b,c,d,e,f) to FRAM address 0x%05X\n", addr);
	writeToFramOpenedFile(fd, addr, 6, buffer, &prms);

	printf("Reading 6 Bytes from FRAM address 0x%05X into buffer and print it\n", addr);
	readOpenedFileFromFram(fd, addr, 6, buffer_res, &prms);
	for (int i=0; i<6; i++) {
		printf("addr: 0x%05X val: %c\t",addr+i,buffer_res[i]);
	}
	printf("\n");
	closeSpiDevice(fd);

	// Write big buffer (buffer size is FRAM size) to Fram device and read it
	fd = openAndConfigSpiDevice(device, &prms);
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

	printf("\nWrite %d Bytes buffer (fill whole FRAM address space)\n", FRAM_SIZE);
	writeToFramOpenedFile(fd, 0x0, FRAM_SIZE, big_buffer, &prms);

	printf("\nRead %d Bytes from FRAM addr %x into myfile.bin\n",FRAM_SIZE, 0x0);
	// readFromFram(device, "myfile.bin", 0x0, FRAM_SIZE, &prms);
	fastReadFromFram(device, "myfile.bin", 0x0, FRAM_SIZE, &prms);

	printf("\ndeleting FRAM (writing ZEROs to whole address space)\n");
	writeToFramOpenedFile(fd, 0x0, FRAM_SIZE, del_buffer, &prms);

	printf("\nReading first and last 8 bytes to check FRAM is deleted\n");
	readOpenedFileFromFram(fd, 0x0, 0x8, big_buffer_res, &prms);
	for (int i=0; i<8; i++) {
		printf("addr: 0x%05X val: %c\t",i,big_buffer_res[i]);
	}
	printf("\n");

	readOpenedFileFromFram(fd, FRAM_SIZE-8, 8, big_buffer_res, &prms);
	for (int i=0; i<8; i++) {
		printf("addr: 0x%05X val: %c\t",FRAM_SIZE-8+i,big_buffer_res[i]);
	}
	printf("\n");

	printf("\nWrite %d Bytes from myfile.bin to FRAM address 0x%05X\n",FRAM_SIZE, 0x0);
	writeToFram(device, "myfile.bin", 0x0, FRAM_SIZE, &prms);

	printf("\nRead %d Bytes from FRAM address 0x%05X into buffer and print it\n", FRAM_SIZE, 0x0);
	readOpenedFileFromFram(fd, 0x0, FRAM_SIZE, big_buffer_res, &prms);
	for (int i=0; i<FRAM_SIZE; i++) {
		printf("addr: 0x%05X val: %c\t",i,big_buffer_res[i]);
		if (big_buffer_res[i] == '8' || big_buffer_res[i] == '\0')
		{
			// skipping 4096 Bytes each time (To avoid massive printing of the whole received buffer)
			i+=0x1000;
			counter+=512;
			printf("\n");
		}
	}
	printf("\nbuffer received with chars: 1-8\t %d times\n", counter);

	printf("\ndeleting FRAM...\n");
	writeToFramOpenedFile(fd, 0x0, FRAM_SIZE, del_buffer, &prms);

	closeSpiDevice(fd);

	printf("done...\n");

	return 0;
}
