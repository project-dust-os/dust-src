// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All rights reserved. Confidential.
 */

/* This is the contract booting. Header universal
 * access between Uefi and kernel, exercise caution
 * when including this header file.
 */

#ifndef DUST_BOOTINFO_H
#define DUST_BOOTINFO_H

#include <stdint.h>
#include <stddef.h>

#define BOOT_MAGIC 0x00534F2074737544 /* little-endian encoding on "Dust OS" */
#define BOOT_VERSION_MAJOR 1
#define BOOT_VERSION_MINOR 0
#define BOOT_HEADER_SIZE 64
#define BOOT_TOTAL_SIZE 288
#define BOOT_DESC_SIZE 32
#define BOOT_ALIGN 8

typedef struct {
	uint64_t magic;
	uint16_t version_major;
	uint16_t version_minor;
	uint32_t header_size;
	uint32_t total_size;
	uint32_t flags;
	uint64_t loader_id;
	uint64_t checksum;
	uint32_t reserved[6];
} boot_info_header;
_Static_assert(sizeof(boot_info_header) == BOOT_HEADER_SIZE,
	      "boot_info_header is 64-bytes");

#define BOOT_FLAG_IDENTITY_MAP (1U << 0)
#define BOOT_FLAG_PAGING (1U << 1)
#define BOOT_FLAG_FRAMEBUFFER (1U << 2)
#define BOOT_FLAG_RSDP (1U << 3)
#define BOOT_FLAG_SMBIOS (1U << 4)
#define BOOT_FLAG_CMDLINE (1U << 5)
#define BOOT_FLAG_INITRD (1U << 6)
#define BOOT_FLAG_MMAP_NORMALIZED (1U << 7)
#define BOOT_FLAG_CHECKSUM (1U << 8)
#define BOOT_FLAG_RESERVED_MASK 0xFFFFFE00U

_Static_assert(BOOT_FLAG_IDENTITY_MAP == 0x1U, "flag identity map now is 0 byte");
_Static_assert(BOOT_FLAG_RSDP == 0x8U, "flag rsdp now is 8 byte");
_Static_assert(BOOT_FLAG_CHECKSUM == 0x100U, "flag checksum now is 256 byte");

typedef struct {
	uint64_t map_addr;
	uint64_t map_bytes;
	uint32_t map_count;
	uint32_t map_desc_size;
	uint32_t map_version;
	uint32_t map_flags;
	uint64_t reserved;
} memory_map;

#define BOOT_MMAP_VERSION 0x1U
#define BOOT_MMAP_SORTED 0x1
#define BOOT_MMAP_MERGED 0x2
#define BOOT_MMAP_NO_OVERLAP 0x4

_Static_assert(sizeof(memory_map) == 40, "memory_map is 40 bytes");

typedef struct {
	uint64_t base;
	uint64_t length;
	uint32_t type;
	uint32_t attributes;
	uint64_t reserved;
} mem_desc;
_Static_assert(sizeof(mem_desc) == BOOT_DESC_SIZE, "mem_desc is 32-bytes");

typedef enum {
	Reserved = 0,
	UsableMemory = 1,
	ImageLoader = 2,
	BootServices = 3,
	RuntimeService = 4,
	AcpiReclaimable = 5,
	AcpiNvs = 6,
	BadMemory = 7,
	Framebuffer = 8,
	Mmio = 9
} mem_loader;

typedef struct {
	uint64_t fb_addr;
	uint64_t fb_size;
	uint32_t fb_width;
	uint32_t fb_height;
	uint32_t fb_pitch;
	uint16_t fb_bpp;
	uint16_t fb_format;
	uint32_t red_mask;
	uint32_t green_mask;
	uint32_t blue_mask;
	uint32_t reserved_mask;
} framebuffer;

#define BOOT_FB_FORMAT_UNKNOWN 0
#define BOOT_FB_FORMAT_RGB 1
#define BOOT_FB_FORMAT_BGR 2
#define BOOT_FB_FORMAT_MASK 3

_Static_assert(sizeof(framebuffer) == 48, "framebuffer is 48 bytes");

typedef struct {
	uint64_t rsdp_addr;
	uint64_t smbios_addr;
	uint32_t table_flags;
	uint32_t reserved;
} firmware_table;

#define BOOT_FW_RSDP 0x1
#define BOOT_FW_XSDT 0x2
#define BOOT_FW_SMBIOS3 0x4

_Static_assert(sizeof(firmware_table) == 24, "firmware_table is 24-bytes");

typedef struct {
	uint64_t kern_phys_base;
	uint64_t kern_phys_end;
	uint64_t kern_entry;
	uint64_t kern_size;
	uint64_t stack_top;
	uint64_t stack_size;
} kernel_and_stack;

_Static_assert(sizeof(kernel_and_stack) == 48, "kernel_and_stack is 48 bytes");

typedef struct {
	uint64_t boot_info_addr;
	uint64_t cmdline_addr;
	uint32_t cmdline_len;
	uint32_t initrd_flags;
	uint64_t initrd_addr;
	uint64_t initrd_size;
	uint64_t hhdm_offset;
} payload;

#define BOOT_INITRD_COMPRESSED 0x1

_Static_assert(sizeof(payload) == 48, "payload is 48 bytes");

typedef struct {
	boot_info_header header;
	memory_map mmap;
	framebuffer fb;
	firmware_table fm_table;
	kernel_and_stack kns;
	payload pl;
	uint8_t tail[16];
} boot_info;
_Static_assert(sizeof(boot_info) == BOOT_TOTAL_SIZE,
	      "boot_info must be 288-bytes struct");
_Static_assert(offsetof(boot_info, tail) == 272, "tail now 272-bytes");
_Static_assert(_Alignof(boot_info) == BOOT_ALIGN,
	      "now boot_info has been align off");
_Static_assert(sizeof(((boot_info *)0)->tail) == 16, "access tail");

#endif // DUST_BOOTINFO_H
