// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) devennw. All Rights Reserved. Confidential
 */

#ifndef BOOT_MEMORY_MAP_H
#define BOOT_MEMORY_MAP_H

#include <stdint.h>
#include <stddef.h>
#include <sys/bootinfo.h>

#define MMAP_PAGE_SIZE 4096
#define MMAP_UEFI_DESC_MIN 40

typedef enum {
	MMAP_OK,
	MMAP_ERR_ARG,
	MMAP_ERR_CAPACITY,
	MMAP_ERR_OVERFLOW,
} mmap_status;

/**
 * Converts `count` UEFI memory descriptors from `raw` into `out`.
 *
 * `desc_size` is the distance between consecutive descriptors, in bytes.
 * It must be at least MMAP_UEFI_DESC_MIN.
 *
 * The caller must provide room for at least `count` entries in `out`;
 * `cap` is the number of entries `out` can hold.
 *
 * Preconditions: `written`, `raw`, and `out` are not NULL, even when
 * `count` is zero.
 *
 * On success, writes exactly `count` entries, sets `*written` to `count`,
 * and returns MMAP_OK. Entries beyond `count` are not touched.
 *
 * On failure, writes no entries, sets `*written` to 0, and returns an
 * mmap_status error. `out` is left unchanged.
 *
 * Each written entry has `reserved` set to zero and its attribute
 * truncated to 32 bits. Does not allocate memory or modify `raw`.
 */

mmap_status mem_conv(const void *raw, size_t desc_size, size_t count,
		     mem_desc *out, size_t cap, size_t *written);

#endif // BOOT_MEMORY_MAP_H
