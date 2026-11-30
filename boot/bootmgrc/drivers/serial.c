// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Rights Reserved. Confidential.
 */

#include <stdint.h>
#include <stddef.h>
#include "serial.h"

enum UART_COM1 {
	DATA = 0,
	IER = 1,
	FCR = 2,
	LCR = 3,
	MCR = 4,
	LSR = 5
};

static inline void io_out(uint16_t port, uint8_t val)
{
	__asm__ volatile("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline uint8_t io_in(uint16_t port)
{
	uint8_t val;

	__asm__ volatile("inb %1, %0" : "=a"(val) : "Nd"(port));
	return val;
}

void serial_init(void)
{
	io_out(BOOT_UART + IER, 0x00);
	io_out(BOOT_UART + LCR, 0x80);
	io_out(BOOT_UART + DATA, 0x01);
	io_out(BOOT_UART + IER, 0x00);
	io_out(BOOT_UART + LCR, 0x03);
	io_out(BOOT_UART + FCR, 0xC7);
	io_out(BOOT_UART + MCR, 0x0B);
}

void serial_putc(char chr)
{
	while ((io_in(BOOT_UART + LSR) & 0x20U) == 0U) {
	}
	io_out(BOOT_UART + DATA, (uint8_t)chr);
}

void serial_write(const char *str)
{
	if (str == 0) {
		return;
	}

	while (*str != '\0') {
		serial_putc(*str++);
	}
}
