// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Rights Reserved. Confidential.
 */

#include <stdint.h>
#include "fmt.h"

size_t fmt_hex(char *out, uint64_t val, unsigned digits)
{
	static const char hex_table[] = "0123456789ABCDEF";

	if (digits > 16U) {
		digits = 16U;
	}

	for (unsigned i = 0; i < digits; ++i) {
		unsigned shift = (digits - 1U - i) * 4U;
		out[i] = hex_table[(val >> shift) & 0xFU];
	}

	out[digits] = '\0';
	return digits;
}

size_t fmt_dec(char *out, uint64_t val)
{
	int8_t tmp[20];
	size_t n = 0;

	do {
		tmp[n++] = (int8_t)('0' + (val % 10U));
		val /= 10U;
	} while (val != 0U);

	for (size_t i = 0; i < n; ++i) {
		out[i] = tmp[n - 1U - i];
	}

	out[n] = '\0';
	return n;
}
