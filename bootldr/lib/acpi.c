// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Right Reserved. Confidential
 */

#include <efi.h>
#include <stdint.h>
#include <stddef.h>
#include "acpi.h"

static const EFI_GUID rsdp_id = { .data1 = 0x8868e871,
				  .data2 = 0xe4f1,
				  .data3 = 0x11d3,
				  .data4 = { 0xbc, 0x22, 0x00, 0x80, 0xc7, 0x3c, 0x88, 0x81 } };

static const EFI_GUID smbios_id = { .data1 = 0xf2fd1544,
				    .data2 = 0x9794,
				    .data3 = 0x4a2c,
				    .data4 = { 0x99, 0x2e, 0xe5, 0xbb, 0xcf, 0x20, 0xe3, 0x94 } };

static bool comp_id(const EFI_GUID *guid, const EFI_GUID *id)
{
	if (guid->data1 != id->data1 || guid->data2 != id->data2 || guid->data3 != id->data3) {
		return false;
	}

	for (size_t i = 0; i < sizeof(guid->data4); i++) {
		if (guid->data4[i] != id->data4[i]) {
			return false;
		}
	}
	return true;
}

bool acpi_init(EFI_CONFIGURATION_TABLE *tb, uintn_t count, firmware_table *fw)
{
	if (fw == NULL) {
		return false;
	}
	*fw = (firmware_table){ 0 };

	if (tb == NULL || count == 0)
		return false;

	for (uintn_t i = 0; i < count; i++) {
		if (comp_id(&tb[i].VendorGuid, &rsdp_id) && tb[i].VendorTable != NULL) {
			fw->rsdp_addr = (uint64_t)tb[i].VendorTable;
			fw->table_flags |= BOOT_FW_RSDP;
		}

		if (comp_id(&tb[i].VendorGuid, &smbios_id) && tb[i].VendorTable != NULL) {
			fw->smbios_addr = (uint64_t)tb[i].VendorTable;
			fw->table_flags |= BOOT_FW_SMBIOS3;
		}
	}

	return true;
}
