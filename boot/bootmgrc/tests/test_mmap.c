// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Rights Reserved. Confidential.
 */

#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/bootinfo.h>
#include "mmap.h"

static int failures = 0;

static void check(int cond, const char *string)
{
	if (!cond) {
		printf("Fail: %s\n", string);
		failures++;
	}
}

int main(void)
{
	// write the fake descriptor
	mem_desc out[1];
	memset(out, 0xEE, sizeof(out));

	unsigned char raw[40];
	memset(raw, 0, sizeof(raw));

	uint32_t type = 7;
	memcpy(raw + 0, &type, sizeof(type));

	uint64_t base = 0x100000;
	memcpy(raw + 8, &base, sizeof base);

	uint64_t pages = 3;
	memcpy(raw + 24, &pages, sizeof(pages));

	uint64_t attr = 0x1234;
	memcpy(raw + 32, &attr, sizeof(attr));

	size_t written = 999;
	// calling function mem_conv() for testing about memory map works on
	// uefi bootloader
	mmap_status stat = mem_conv(raw, sizeof(raw), 1, out, 1, &written);
	check(stat == MMAP_OK, "stat is must be MMAP_OK");
	check(written == 1, "written is must be 1");
	check(out[0].base == 0x100000, " base must be 0x100000");
	check(out[0].length == 3 * MMAP_PAGE_SIZE, "length must be 12288");
	check(out[0].type == UsableMemory, " the type it must be UsableMemory");
	check(out[0].attributes == 0x1234, "attribute must be 0x1234");
	check(out[0].reserved == 0, "reserved is 0 (leteral)");

	if (failures == 0) {
		printf("All test is success\n");
	} else {
		printf("the test fail\n");
	}

	return failures != 0;
}
