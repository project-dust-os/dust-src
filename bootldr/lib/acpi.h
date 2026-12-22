// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Right Reserved. Confidential
 */

#ifndef DUST_ACPI_H
#define DUST_ACPI_H

#include <stdint.h>
#include <stddef.h>
#include <efi.h>
#include <sys/bootinfo.h>

/* This function inputs data from the EFI_CONFIGURATION_TABLE and transfers it to the firmware_table,
 * where it will be used by the kernel.
 *
 * Inverting the boolean value: if the boolean is set to `false`, an "invalid argument" error will
 * occur or the ACPI scan will fail to execute properly; if the boolean is set to `true`, the ACPI
 * scan is considered complete.
 *
 * This function does not allocate memory.
 */
bool acpi_init(EFI_CONFIGURATION_TABLE *tb, uintn_t count, firmware_table *fw);

#endif
