#ifndef FRAMLIB_H
#define FRAMLIB_H

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/ioctl.h>
#include <unistd.h>
#include <linux/spi/spidev.h>

#ifndef SPE_DEV
#define SPE_DEV "/dev/spidev1.0"
#endif

#ifndef FRAM_ID
#define FRAM_ID "072EC2"
#endif

// Transmit buffer size = PAGE_SIZE + BUFF_OFST

#ifndef BUFF_OFST	// OPCODE + ADDRESS SIZE (num of bytes)
#define BUFF_OFST 4
#endif

#ifndef PAGE_SIZE
#define PAGE_SIZE 0x0800	// 2048 Bytes
#endif

#ifndef ID_START_OFST
#define ID_START_OFST 1
#endif

// FRAM SIZE: 0x4000 = 16KB, 0x100000 = 1024KB
#ifndef FRAM_SIZE
#define FRAM_SIZE 0x100000
#endif

// Set default SPI Parameters
#ifndef SPI_MODE					// SPI MODE: Active low = 0, Active high = 4 (SPI_CS_HIGH)
#define SPI_MODE SPI_MODE_0			// ACTIVE LOW
#endif
#ifndef SPEED_HZ					// SPI SPEED
#define SPEED_HZ		40000000	// 40 Mhz
#endif
#ifndef SPI_DELAY 					// delay after the last bit transfer
#define SPI_DELAY 		0 			// 0 usecs
#endif
#ifndef BITS_PER_WORD				// temporary override of the device's wordsize
#define BITS_PER_WORD	8 			// 8 bits
#endif

// SPI parameters struct
typedef struct spi_params {
	uint8_t mode;
	uint32_t speed;
	uint16_t delay;
	uint8_t bits;
} spi_params;

//Opcode commands for FRAM device
enum OPCODE {
	WRSR  = 0x01, // Write status Register (Not implemented)
	WRITE = 0x02, // Write memory data
	READ  = 0x03, // Read memory data
	WRDI  = 0x04, // Reset write enable latch
	RDSR  = 0x05, // Read status register
	WREN  = 0x06, // Set enable latch
	FSTRD = 0x0B, // Fast read memory data
	SLEEP = 0xB9, // Enter sleep mode (Not implemented)
	RDID  = 0x9F  // Read device ID
};

int readIDFram(const char* device, uint8_t* res, struct spi_params *prms);

int readStatusRegister(const char* device, uint8_t* rdsr, struct spi_params *prms);

int readFromFram(const char* device, const char* fileName, uint32_t address, size_t nbytes, struct spi_params *prms);

int fastReadFromFram(const char* device, const char* fileName, uint32_t address, size_t nbytes, struct spi_params *prms);

int writeToFram(const char* device, const char* fileName, uint32_t address, size_t nbytes, struct spi_params *prms);

int openAndConfigSpiDevice(const char* device, struct spi_params *prms);

int readOpenedFileFromFram(const int fd, uint32_t address, size_t nbytes, uint8_t *rxbuf, struct spi_params *prms);

int writeToFramOpenedFile(const int fd, uint32_t address, size_t nbytes, uint8_t *buffer, struct spi_params *prms);

void closeSpiDevice(const int fd);

#endif /* FRAMLIB_H */
