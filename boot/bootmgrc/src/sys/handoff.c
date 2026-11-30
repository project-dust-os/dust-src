// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Rights Reserved. Confidential.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <include/bootinfo.h>
#include <drivers/serial.h>
#include <lib/fmt.h>
#include "handoff.h"

static void handoff_hex(uint64_t value, unsigned width)
{
	char text[17];

	fmt_hex(text, value, width);
	serial_write(text);
}

static void handoff_dec(uint64_t value)
{
	char text[21];

	fmt_dec(text, value);
	serial_write(text);
}

bool handoff_build(boot_info *bi, uint32_t flags)
{
	if (!bi) {
		return false;
	}

	uint8_t *hdr = (uint8_t *)&bi->header;
	for (size_t i = 0; i < sizeof(bi->header); i++) {
		hdr[i] = 0;
	}

	for (size_t i = 0; i < sizeof(bi->tail); i++) {
		bi->tail[i] = 0;
	}

	bi->header.magic = BOOT_MAGIC;
	bi->header.version_major = BOOT_VERSION_MAJOR;
	bi->header.version_minor = BOOT_VERSION_MINOR;
	bi->header.header_size = BOOT_HEADER_SIZE;
	bi->header.total_size = BOOT_TOTAL_SIZE;
	bi->header.flags = flags;
	bi->header.loader_id = 0;
	bi->header.checksum = 0;

	bi->pl.boot_info_addr = (uint64_t)bi;

	return true;
}

void handoff_dump(const boot_info *bi)
{
	if (bi == NULL) {
		serial_write("The value is NULL");
		return;
	}

	// header logging
	serial_write("[Handoff] Magic=0x");
	handoff_hex(bi->header.magic, 16);
	serial_write("\r\n");

	serial_write("Size=");
	handoff_dec(bi->header.header_size);
	serial_write("\r\n");

	serial_write("Version=");
	handoff_dec(bi->header.version_major);
	serial_write("\r\n");

	serial_write("Total size=");
	handoff_dec(bi->header.total_size);
	serial_write("\r\n");

	serial_write("Flags=");
	handoff_hex(bi->header.flags, 8);
	serial_write("\r\n");

	// memory map logging
	serial_write("[Memory] Memory address=0x");
	handoff_hex(bi->mmap.map_addr, 16);
	serial_write("\r\n");

	serial_write("Bytes=");
	handoff_dec(bi->mmap.map_bytes);
	serial_write("\r\n");

	serial_write("Count=");
	handoff_dec(bi->mmap.map_count);
	serial_write("\r\n");

	serial_write("Descriptor=");
	handoff_dec(bi->mmap.map_desc_size);
	serial_write("\r\n");

	serial_write("Version=");
	handoff_dec(bi->mmap.map_version);
	serial_write("\r\n");

	serial_write("Flags=");
	handoff_dec(bi->mmap.map_flags);
	serial_write("\r\n");

	// Framebuffer logging
	serial_write("[Framebuffer] address=");
	handoff_hex(bi->fb.fb_addr, 16);
	serial_write("\r\n");

	serial_write("Size=");
	handoff_dec(bi->fb.fb_size);
	serial_write("\r\n");

	serial_write("Pitch=");
	handoff_dec(bi->fb.fb_pitch);
	serial_write("\r\n");

	serial_write("Pixel width=");
	handoff_dec(bi->fb.fb_width);
	serial_write("\r\n");

	serial_write("Pixel height=");
	handoff_dec(bi->fb.fb_height);
	serial_write("\r\n");

	serial_write("Byte per pixel=");
	handoff_hex(bi->fb.fb_bpp, 8);
	serial_write("\r\n");

	serial_write("Pixel format=");
	handoff_hex(bi->fb.fb_format, 8);
	serial_write("\r\n");

	// Firmware logging
	serial_write("[Firmware] Rsdp address=0x");
	handoff_hex(bi->fm_table.rsdp_addr, 16);
	serial_write("\r\n");

	serial_write("Smbios address=0x");
	handoff_hex(bi->fm_table.smbios_addr, 16);
	serial_write("\r\n");

	serial_write("Table Flags=0x");
	handoff_hex(bi->fm_table.table_flags, 8);
	serial_write("\r\n");
}
