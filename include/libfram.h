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

#ifndef SPI_MODE	// set to 4 for SPI_CS_HIGH (Active HIGH)
#define SPI_MODE SPI_MODE_0
#endif

// Transmit buffer size = PAGE_SIZE + BUFF_OFST

#ifndef BUFF_OFST	// OPCODE + ADDRESS SIZE (num of bytes)
#define BUFF_OFST 3
#endif

#ifndef PAGE_SIZE
#define PAGE_SIZE 0x0800	// 2048 Bytes
#endif

#ifndef ID_START_OFST
#define ID_START_OFST 7
#endif

// FRAM SIZE: 0x4000 = 16KB, 0x100000 = 1024KB
#ifndef FRAM_SIZE
#define FRAM_SIZE 0x4000
#endif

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

int readIDFram(const char* device, uint32_t speed, uint8_t mode, size_t len, uint16_t delay, uint8_t bits, uint8_t* res, int size);

int readStatusRegister(const char* device, uint32_t speed, uint8_t mode, size_t len, uint16_t delay, uint8_t bits, uint8_t* rdsr);

int readFromFram(const char* device, const char* fileName, uint32_t speed, uint8_t mode, uint16_t delay, uint8_t bits, size_t nbytes);

int fastReadFromFram(const char* device, const char* fileName, uint32_t speed, uint8_t mode, uint16_t delay, uint8_t bits, size_t nbytes);

int writeToFram(const char* device, const char* fileName, uint32_t speed, uint8_t mode, uint16_t delay, uint8_t bits);

int openAndConfigSpiDevice(const char* device, uint32_t speed, uint8_t mode);

int readOpenedFileFromFram(const int fd, uint32_t speed, uint16_t delay, uint8_t bits, size_t nbytes, uint8_t *rxbuf);

int writeToFramOpenedFile(const int fd, uint32_t speed, uint16_t delay, uint8_t bits, size_t nbytes, uint8_t *buffer);

void closeSpiDevice(const int fd);

#endif /* FRAMLIB_H */
