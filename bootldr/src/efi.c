// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Rights Reserved. Confidential
 */

#include <efi.h>
#include <stdint.h>
#include <stddef.h>
#include <mm/mmap.h>
#include <sys/handoff.h>
#include <sys/bootinfo.h>
#include <drivers/serial.h>
#include <drivers/gop.h>

#define MAX_MAP_ENTRY 512
#define DESC_MIN 40
#define VERSION_EFI 1

static boot_info bi;
static mem_desc map[MAX_MAP_ENTRY];
static EFI_MEMORY_DESCRIPTOR raw_map[MAX_MAP_ENTRY];

EFI_STATUS EFIAPI efi_main(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
	// disable compiler warnings from ImageHandle
	(void)ImageHandle;

	EFI_BOOT_SERVICES *bs = (EFI_BOOT_SERVICES *)SystemTable->BootServices;

	size_t size = 0;
	uintn_t key = 0;
	uint64_t desc_size = 0;
	uint32_t version = 0;
	uint64_t written = 0;
	uint64_t count = 0;
	uintn_t capacity = sizeof(raw_map);

	EFI_STATUS stat = bs->GetMemoryMap(&size, NULL, &key, &desc_size, &version);
	if (stat != EFI_BUFFER_TOO_SMALL || size == 0 || size > sizeof(raw_map) ||
	    desc_size < DESC_MIN || desc_size > size || version != VERSION_EFI) {
		return EFI_BUFFER_TOO_SMALL;
	}

	stat = bs->GetMemoryMap(&capacity, raw_map, &key, &desc_size, &version);
	if (stat != EFI_SUCCESS || capacity > sizeof(raw_map) || capacity < desc_size ||
	    desc_size < DESC_MIN || version != VERSION_EFI || capacity % desc_size != 0) {
		return EFI_LOAD_ERROR;
	}
	count = capacity / desc_size;

	if (count == 0 || count > MAX_MAP_ENTRY) {
		return EFI_LOAD_ERROR;
	}

	mmap_status map_stat = mem_conv(raw_map, desc_size, count, map, MAX_MAP_ENTRY, &written);
	if (map_stat != MMAP_OK || written != count) {
		return EFI_LOAD_ERROR;
	}

	bool gop = gop_data(bs, &bi.fb);
	if (!gop) {
		return EFI_LOAD_ERROR;
	}
	handoff_build(&bi, BOOT_FLAG_MMAP_NORMALIZED | BOOT_FLAG_FRAMEBUFFER);

	bi.mmap.map_addr = (uint64_t)map;
	bi.mmap.map_bytes = written * BOOT_DESC_SIZE;
	bi.mmap.map_count = written;
	bi.mmap.map_desc_size = BOOT_DESC_SIZE;
	bi.mmap.map_version = BOOT_MMAP_VERSION;
	bi.mmap.map_flags = 0;

	serial_init();
	handoff_dump(&bi);

	return EFI_SUCCESS;
}
