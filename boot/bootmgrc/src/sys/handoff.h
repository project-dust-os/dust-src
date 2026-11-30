// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All rights reserved. Confidential.
 */

#ifndef DUST_HANDOFF_H
#define DUST_HANDOFF_H

#include <stdbool.h>
#include <stdint.h>
#include <include/bootinfo.h>

bool handoff_build(boot_info *bi, uint32_t flags);
void handoff_dump(const boot_info *bi);

#endif /* DUST_HANDOFF_H */
