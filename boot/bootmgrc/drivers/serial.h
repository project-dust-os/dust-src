// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Rights Reserved. Confidential.
 */

#ifndef DUST_SERIAL_H
#define DUST_SERIAL_H

#include <stdint.h>

#define BOOT_UART 0x3F8

void serial_init(void);
void serial_putc(char);
void serial_write(const char *str);

#endif
