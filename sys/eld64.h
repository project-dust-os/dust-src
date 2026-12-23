// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All rights reserved. Confidential.
 */

#ifndef _ELD64_H
#define _ELD64_H

#include <stdint.h>
#include <stddef.h>

#define ELD_IDENT 8

typedef struct {
	unsigned char e_ident[ELD_IDENT]; /* File Identification */
	uint32_t e_version; /* Eld format version */
	uint32_t e_header_size;
	uint32_t e_flags;
	uint16_t e_kind;
	uint16_t e_arch;
	uint64_t e_entry;
	uint32_t e_segment_count;
	uint32_t e_segment_table_offset;
	uint64_t e_image_size;
	uint32_t e_checksum;
	uint32_t e_reserved0;
	uint64_t e_reserved1;
} Eld64_hdr;

#define ELD_HEADER_SIZE 64
#define ELD_SEGMENT_SIZE 64
#define ELD_MAX_SEGMENTS 64
#define ELD_VERSION 1
#define ELD_KIND_EXEC 1
#define ELD_ARCH_X86_64 1

_Static_assert(sizeof(Eld64_hdr) == ELD_HEADER_SIZE);

typedef struct {
	uint32_t sg_flags; // sg_flags: Bit 0 read, Bit 1 write, Bit 2 execute, Bit 3-31 must be 0
	uint32_t sg_reserved0;
	uint64_t sg_file_offset; // offset of segment data in the image
	uint64_t sg_file_size; // Number of bytes stored in the image
	uint64_t sg_vaddr; // link-time virtual address
	uint64_t sg_paddr; // physical load address
	uint64_t sg_mem_size; // size of the segment in memory, including zero-filled tail
	uint64_t sg_attribute; // required alignment; 0 or 1 means no requirement
	uint64_t sg_reserved1;
} Eld64_segment;

#define ELD_SEG_R 0x1
#define ELD_SEG_W 0x2
#define ELD_SEG_X 0x4
#define ELD_SEG_RWX 0x7

#endif
