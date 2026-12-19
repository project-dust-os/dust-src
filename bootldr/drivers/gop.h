// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Right Reserved. Confidential
 */

#ifndef DUST_GOP_H
#define DUST_GOP_H

#include <efi.h>
#include <stdint.h>
#include <stddef.h>
#include <sys/bootinfo.h>

/* This function takes EFI_BOOT_SERVICES and a framebuffer—representing the
 * memory addresses of individual pixels—as input.
 *
 * The framebuffer is populated only if the operation is successful.
 *
 * Returns false if the GOP (Graphics Output Protocol) is unavailable or if the
 * provided data is invalid.
 *
 * Does not allocate memory and does not perform any drawing.
 */
bool gop_data(EFI_BOOT_SERVICES *bs, framebuffer *fmb);

#endif
