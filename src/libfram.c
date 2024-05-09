#include "libfram.h"


static void initBuffers(uint8_t* txbuf, uint8_t* rxbuf);
static int openSpiDevice(const char* device);
static FILE* openFile(const char* fileName, const char* mode);
static int configSpiDevice(int fd, uint32_t speed, uint8_t mode);
static int transferData(int fd, uint8_t const *txbuf, uint8_t const *rxbuf, size_t len, uint16_t delay, uint32_t speed, uint8_t bits);
static int writeEnableLatch(const char* device, uint32_t speed, uint8_t mode, size_t len, uint16_t delay, uint8_t bits);
static int resetWriteEnableLatch(const char* device, uint32_t speed, uint8_t mode, size_t len, uint16_t delay, uint8_t bits);
static int setFramAddress(uint8_t* txbuf, uint32_t address);

int openAndConfigSpiDevice(const char* device, uint32_t speed, uint8_t mode)
{
	int fd = -1;

	// Open SPI device
	fd = openSpiDevice(device);

	if (fd == EXIT_FAILURE)
	{
		return EXIT_FAILURE;
	}

	// Set SPI mode and speed
	if (configSpiDevice(fd, speed, mode))
	{
		return EXIT_FAILURE;
	}

	return fd;
}

int readOpenedFileFromFram(const int fd, uint32_t speed, uint16_t delay, uint8_t bits, size_t nbytes, uint8_t *rxbuf)
{
	int i = 0;
	uint8_t txbuf[PAGE_SIZE + BUFF_OFST] = { 0 };
	uint8_t rxbuf_tmp[PAGE_SIZE + BUFF_OFST] = { 0 };
	uint32_t address = 0;
	size_t nbytes_tmp = 0;
	nbytes_tmp = nbytes;

	if (nbytes == 0)
	{
		return EXIT_FAILURE;
	}

	for (i = 0; i < (nbytes / PAGE_SIZE) + 1; i++)
	{
		txbuf[0] = READ;                  // Opcode for read memory data
		setFramAddress(txbuf, address);

		if (transferData(fd, txbuf, rxbuf_tmp, PAGE_SIZE + BUFF_OFST, delay, speed, bits))
		{
			return EXIT_FAILURE;
		}

		uint16_t m = BUFF_OFST;
		while(m < PAGE_SIZE + BUFF_OFST && nbytes_tmp > 0) {
			rxbuf[m-BUFF_OFST + i*PAGE_SIZE] = rxbuf_tmp[m];
			m++;
			nbytes_tmp--;
		}

		// Advance address
		address += PAGE_SIZE;
	}

	return EXIT_SUCCESS;
}

int writeToFramOpenedFile(const int fd, uint32_t speed, uint16_t delay, uint8_t bits, size_t nbytes, uint8_t *buffer)
{
	int i = 0, j = 0;
	uint8_t txbuf[PAGE_SIZE + BUFF_OFST] = { 0 };
	uint8_t rxbuf[PAGE_SIZE + BUFF_OFST] = { 0 };
	uint8_t txbuf_for_latch[2] = { 0 };
	uint8_t rxbuf_for_latch[2] = { 0 };
	uint32_t address = 0;
	size_t nbytes_tmp = 0;
	nbytes_tmp = nbytes;

	for (i = 0; i < ((nbytes / PAGE_SIZE) + 1 ) ; i++) {

		// Send "Write enable" command
		txbuf_for_latch[0] = WREN;
		if(transferData(fd, txbuf_for_latch, rxbuf_for_latch, 1, delay, speed, bits)) {
			return EXIT_FAILURE;
		}

		txbuf[0] = WRITE;                  // Opcode for write memory data
		setFramAddress(txbuf, address);

		j = BUFF_OFST;
		while (j < PAGE_SIZE + BUFF_OFST && nbytes_tmp > 0 ) {
			txbuf[j] = buffer[j - BUFF_OFST + i*PAGE_SIZE];
			j++;
			nbytes_tmp--;
		}

		if (transferData(fd, txbuf, rxbuf, PAGE_SIZE + BUFF_OFST, delay, speed, bits)) {
			return EXIT_FAILURE;
		}

		address += PAGE_SIZE;
	}
	return EXIT_SUCCESS;
}

void closeSpiDevice(const int fd)
{
	close(fd);
}

static FILE* openFile(const char* fileName, const char* mode) {
	
	FILE *file = NULL;
	
	file = fopen(fileName, mode);

	if (!file) {
		fprintf(stderr,"ERR:  failed to open file %s, ERRNO:%s\n",fileName, strerror(errno));
		return NULL;
	}

	return file;
}

static int setFramAddress(uint8_t* txbuf, uint32_t address) {
	if (BUFF_OFST == 4){
		txbuf[1] = (address >> 16) & 0xFF;
		txbuf[2] = (address >> 8 ) & 0xFF;
		txbuf[3] = address & 0xFF;
	} else if (BUFF_OFST == 3){
		txbuf[1] = (address >> 8 ) & 0xFF;
		txbuf[2] = address & 0xFF;
	} else {
		printf("Invalid size of address - please set BUFF_OFST");
	}

	return EXIT_SUCCESS;
}

static int openSpiDevice(const char* device) {
	
	int fd = -1;

	fd = open(device, O_RDWR);	
	
	if (fd == -1) {
		fprintf(stderr,"ERR: failed to open SPI device %s, ERRNO: %s\n",device ,strerror(errno));
		return EXIT_FAILURE;
	}
	
	return fd;
}

static int configSpiDevice(int fd, uint32_t speed, uint8_t mode) {

	if (ioctl(fd, SPI_IOC_WR_MODE, &mode) < 0) {
		fprintf(stderr,"ERR: failed to setting SPI mode, ERRNO: %s\n",strerror(errno));
		return EXIT_FAILURE;
	}

	if (ioctl(fd, SPI_IOC_WR_MAX_SPEED_HZ, &speed) < 0) {
		fprintf(stderr,"ERR: failed to setting SPI speed, ERRNO: %s\n",strerror(errno));
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}

static int transferData(int fd, uint8_t const *txbuf, uint8_t const *rxbuf, size_t len, uint16_t delay, uint32_t speed, uint8_t bits) {

	struct spi_ioc_transfer transfer = {
		.tx_buf = (unsigned long)txbuf,
		.rx_buf = (unsigned long)rxbuf,
		.len = len,
		.delay_usecs = delay,
		.speed_hz = speed,
		.bits_per_word = bits,
	};

	if (ioctl(fd, SPI_IOC_MESSAGE(1), &transfer) < 0) {
		fprintf(stderr,"ERR: failed to sending SPI message, ERRNO: %s\n",strerror(errno));
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}

static void initBuffers(uint8_t* txbuf, uint8_t* rxbuf) {
	for (int i=0; i<PAGE_SIZE; i++) {
		txbuf[i] = 0;
		rxbuf[i] = 0;
	}
}

int readIDFram(const char* device, uint32_t speed, uint8_t mode, size_t len, uint16_t delay, uint8_t bits, uint8_t* res, int size) { 
	int fd = -1;
	uint8_t txbuf[10] = {0}, rxbuf[10] = {0};

	// Open SPI device
	fd = openSpiDevice(device);
	if(fd == EXIT_FAILURE) {
		return EXIT_FAILURE;
	}

	// Set SPI mode and speed
	if(configSpiDevice(fd, speed, mode)) {
		return EXIT_FAILURE;
	}

	// Send "Read JEDEC ID" command
	txbuf[0] = RDID;
	if(transferData(fd, txbuf, rxbuf, len, delay, speed, bits)) {
		return EXIT_FAILURE;
	}

	for(int i=0; i<size; i++) {
		res[i] = rxbuf[ID_START_OFST + i];
	}

	close(fd);
	return EXIT_SUCCESS;
}

int readStatusRegister(const char* device, uint32_t speed, uint8_t mode, size_t len, uint16_t delay, uint8_t bits, uint8_t* rdsr) {
	int fd = -1;
	uint8_t txbuf[2] = {0}, rxbuf[2] = {0};

	// Open SPI device
	fd = openSpiDevice(device);
	if(fd == EXIT_FAILURE) {
		return EXIT_FAILURE;
	}

	// Set SPI mode and speed
	if(configSpiDevice(fd, speed, mode)) {
		return EXIT_FAILURE;
	}

	// Send "Read Status Register (RDSR)" command
	txbuf[0] = RDSR;
	if(transferData(fd, txbuf, rxbuf, len, delay, speed, bits)) {
		return EXIT_FAILURE;
	}

	*rdsr = rxbuf[1];

	// Close SPI device
	close(fd);
	return EXIT_SUCCESS;
}

static int writeEnableLatch(const char* device, uint32_t speed, uint8_t mode, size_t len, uint16_t delay, uint8_t bits) {
	int fd = -1;
	uint8_t txbuf[2] = {0}, rxbuf[2] = {0};

	// Open SPI device
	fd = openSpiDevice(device);
	if(fd == EXIT_FAILURE) {
		return EXIT_FAILURE;
	}

	// Set SPI mode and speed
	if(configSpiDevice(fd, speed, mode)) {
		return EXIT_FAILURE;
	}

	// Send "Write enable" command
	txbuf[0] = WREN;
	if(transferData(fd, txbuf, rxbuf, len, delay, speed, bits)) {
		return EXIT_FAILURE;
	}

	close(fd);
	return EXIT_SUCCESS;
}

static int resetWriteEnableLatch(const char* device, uint32_t speed, uint8_t mode, size_t len, uint16_t delay, uint8_t bits) {
	int fd = -1;
	uint8_t txbuf[2] = {0}, rxbuf[2] = {0};

	// Open SPI device
	fd = openSpiDevice(device);
	if(fd == EXIT_FAILURE) {
		return EXIT_FAILURE;
	}

	// Set SPI mode and speed
	if(configSpiDevice(fd, speed, mode)) {
		return EXIT_FAILURE;
	}

	// Send "Reset write enable latch" command
	txbuf[0] = WRDI;
	if(transferData(fd, txbuf, rxbuf, len, delay, speed, bits)) {
		return EXIT_FAILURE;
	}

	close(fd);
	return EXIT_SUCCESS;
}

int writeToFram(const char* device, const char* fileName, uint32_t speed, uint8_t mode, uint16_t delay, uint8_t bits) {
	int fd = -1, i = 0, j = 0;
	uint8_t txbuf[PAGE_SIZE + BUFF_OFST] = {0}, rxbuf[PAGE_SIZE + BUFF_OFST] = {0};
	uint32_t address = 0;
	size_t read_count = 0;
	FILE *file = NULL;

	// Open file
	file = openFile(fileName, "rb");
	if(file == NULL) {
		return EXIT_FAILURE;
	}

	// Open SPI device
	fd = openSpiDevice(device);
	if(fd == EXIT_FAILURE) {
		return EXIT_FAILURE;
	}

	// Set SPI mode and speed
	if(configSpiDevice(fd, speed, mode)) {
		return EXIT_FAILURE;
	}

	for (i=0; i<(FRAM_SIZE/PAGE_SIZE); i++) {
		if(feof(file)) {
			break;
		}

		// Set write enable
		if(writeEnableLatch(device, speed, mode, 1, delay, bits)) {
			return EXIT_FAILURE;		
		}

		txbuf[0] = WRITE;	// Opcode for write memory data
		setFramAddress(txbuf, address);

		j = BUFF_OFST;
		while ( j < PAGE_SIZE + BUFF_OFST && !feof(file) ) {
			read_count = fread(&txbuf[j], 1, 1, file);
			j++;
		}

		if(transferData(fd, txbuf, rxbuf, j, delay, speed, bits)) {
			return EXIT_FAILURE;		
		}

		address += PAGE_SIZE;
		initBuffers(txbuf, rxbuf);
	}
	
	// Close SPI device
	close(fd);

	// Close file
	fclose(file);
	return EXIT_SUCCESS;
}

int readFromFram(const char* device, const char* fileName, uint32_t speed, uint8_t mode, uint16_t delay, uint8_t bits, size_t nbytes) {
	int fd = -1, i = 0, j = 0;
	uint8_t txbuf[PAGE_SIZE + BUFF_OFST] = {0}, rxbuf[PAGE_SIZE + BUFF_OFST] = {0};
	uint32_t address = 0;
	size_t read_count = 0, file_size = 0;
	FILE *file = NULL;

	// Open file for reading from FRAM device
	file = openFile(fileName, "wb");
	if(file == NULL) {
		return EXIT_FAILURE;
	}

	// Open SPI device
	fd = openSpiDevice(device);
	if(fd == EXIT_FAILURE) {
		return EXIT_FAILURE;
	}

	// Set SPI mode and speed
	if(configSpiDevice(fd, speed, mode)) {
		return EXIT_FAILURE;
	}

	for (i=0; i<(FRAM_SIZE/PAGE_SIZE); i++) {
		if(nbytes == 0) {
			break;
		}

		txbuf[0] = READ;	// Opcode for read memory data
		setFramAddress(txbuf, address);

		if(transferData(fd, txbuf, rxbuf, PAGE_SIZE + BUFF_OFST, delay, speed, bits)) {
			return EXIT_FAILURE;		
		}

		j = BUFF_OFST;
		while (j < PAGE_SIZE + BUFF_OFST && nbytes > 0) {
			read_count = fwrite(&rxbuf[j], 1, 1, file);
			nbytes--;
			j++;
		}

		initBuffers(txbuf, rxbuf);
		address += PAGE_SIZE;
	}

	// Get size of file and set file position to begining
	fseek(file, 0, SEEK_END);
	file_size = ftell(file);
	fseek(file, 0, SEEK_SET);

	// Close SPI device
	close(fd);

	// Close file
	fclose(file);
	return EXIT_SUCCESS;
}

int fastReadFromFram(const char* device, const char* fileName, uint32_t speed, uint8_t mode, uint16_t delay, uint8_t bits, size_t nbytes) {
	int fd = -1, i = 0, j = 0;
	uint8_t txbuf[PAGE_SIZE + BUFF_OFST + 1] = {0}, rxbuf[PAGE_SIZE + BUFF_OFST + 1] = {0};
	uint32_t address = 0;
	size_t read_count = 0, file_size = 0;
	FILE *file = NULL;

	// Open file for reading from FRAM device
	file = openFile(fileName, "wb");
	if(file == NULL) {
		return EXIT_FAILURE;
	}

	// Open SPI device
	fd = openSpiDevice(device);
	if(fd == EXIT_FAILURE) {
		return EXIT_FAILURE;
	}

	// Set SPI mode and speed
	if(configSpiDevice(fd, speed, mode)) {
		return EXIT_FAILURE;
	}

	for (i=0; i<(FRAM_SIZE/PAGE_SIZE); i++) {
		if(nbytes == 0) {
			break;
		}

		txbuf[0] = FSTRD;	// Opcode for fast read memory data
		setFramAddress(txbuf, address);

		if(transferData(fd, txbuf, rxbuf, PAGE_SIZE + BUFF_OFST + 1, delay, speed, bits)) {
			return EXIT_FAILURE;		
		}

		j = BUFF_OFST + 1;
		while (j < PAGE_SIZE + BUFF_OFST + 1 && nbytes > 0) {
			read_count = fwrite(&rxbuf[j], 1, 1, file);
			nbytes--;
			j++;

		}

		initBuffers(txbuf, rxbuf);
		address += PAGE_SIZE;
	}

	// Get size of file and set file position to begining
	fseek(file, 0, SEEK_END);
	file_size = ftell(file);
	fseek(file, 0, SEEK_SET);

	// Close SPI device
	close(fd);

	// Close file
	fclose(file);
	return EXIT_SUCCESS;
}
