// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) devennw. All Rights Reserved. Confidential
 */

#include <stdint.h>
#include <stddef.h>
#include <sys/bootinfo.h>
#include "mmap.h"

static uint32_t read_mmap32(const uint8_t *ptr)
{
	uint32_t val;
	__builtin_memcpy(&val, ptr, sizeof(val));
	return val;
}

static uint64_t read_mmap64(const uint8_t *ptr)
{
	uint64_t val;
	__builtin_memcpy(&val, ptr, sizeof(val));
	return val;
}

static uint32_t mmap_types(const uint32_t raw_buf)
{
	static const mem_loader table[] = {
		Reserved,     ImageLoader,     ImageLoader,    BootServices,
		BootServices, RuntimeService,  RuntimeService, UsableMemory,
		BadMemory,    AcpiReclaimable, AcpiNvs,	       Mmio,
		Mmio,	      Reserved,	       Reserved
	};
	const size_t n = sizeof(table) / sizeof(table[0]);
	return raw_buf < n ? (uint32_t)table[raw_buf] : (uint32_t)Reserved;
}

mmap_status mem_conv(const void *raw, size_t desc_size, size_t count,
		     mem_desc *out, size_t cap, size_t *written)
{
	if (written == NULL)
		return MMAP_ERR_ARG;
	*written = 0;

	if (raw == NULL || out == NULL)
		return MMAP_ERR_ARG;

	if (desc_size < MMAP_UEFI_DESC_MIN)
		return MMAP_ERR_ARG;

	if (cap < count) {
		*written = 0;
		return MMAP_ERR_CAPACITY;
	}

	for (size_t i = 0; i < count; ++i) {
		const uint8_t *ptr = (const uint8_t *)raw + (i * desc_size);
		uint64_t base = read_mmap64(ptr + 8);
		uint64_t pages = read_mmap64(ptr + 24);

		if (pages > UINT64_MAX / MMAP_PAGE_SIZE)
			return MMAP_ERR_OVERFLOW;
		uint64_t length = pages * MMAP_PAGE_SIZE;

		if (base > UINT64_MAX - length)
			return MMAP_ERR_OVERFLOW;
	}

	for (size_t i = 0; i < count; ++i) {
		const uint8_t *p = (const uint8_t *)raw + (i * desc_size);

		out[i].base = read_mmap64(p + 8);
		out[i].length = read_mmap64(p + 24) * MMAP_PAGE_SIZE;
		out[i].type = mmap_types(read_mmap32(p + 0));
		out[i].attributes = (uint32_t)read_mmap64(p + 32);
		out[i].reserved = 0;
	}
	*written = count;

	return MMAP_OK;
}
