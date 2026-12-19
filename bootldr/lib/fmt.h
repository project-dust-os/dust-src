// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Rights Reserved. Confidential.
 */

#ifndef BOOT_FMT_H
#define BOOT_FMT_H

#include <stdint.h>
#include <stddef.h>

size_t fmt_hex(char *out, uint64_t val, unsigned digits);
size_t fmt_dec(char *out, uint64_t val);

#endif
