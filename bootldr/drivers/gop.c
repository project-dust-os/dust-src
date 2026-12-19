// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Right Reserved. Confidential
 */

#include <efi.h>
#include <stdint.h>
#include <stddef.h>
#include <sys/bootinfo.h>
#include <drivers/gop.h>

static EFI_GUID guid = { .data1 = 0x9042a9de,
			 .data2 = 0x23dc,
			 .data3 = 0x4a38,
			 .data4 = { 0x96, 0xfb, 0x7a, 0xde, 0xd0, 0x80, 0x51, 0x6a } };

bool gop_data(EFI_BOOT_SERVICES *bs, framebuffer *fmb)
{
	EFI_GOP *gop;
	EFI_GOP_MODE *mode;
	EFI_GOP_MODE_INFO *info;

	if (bs == nullptr || fmb == nullptr) {
		return false;
	}

	void *interface = nullptr;
	EFI_STATUS protocol = bs->LocateProtocol(&guid, nullptr, &interface);
	if (protocol != EFI_SUCCESS || interface == nullptr) {
		return false;
	}

	gop = (EFI_GOP *)interface;
	if (gop->Mode == nullptr)
		return false;

	mode = (EFI_GOP_MODE *)gop->Mode;
	if (mode->Info == nullptr)
		return false;
	info = (EFI_GOP_MODE_INFO *)mode->Info;

	if (mode->SizeOfInfo < sizeof(EFI_GOP_MODE_INFO) || info->HorizontalResolution == 0 ||
	    info->VerticalResolution == 0) {
		return false;
	}
	uint64_t pitch = info->PixelsPerScanLine * 4;
	uint64_t height = info->VerticalResolution;
	uint64_t width = info->HorizontalResolution;

	if (info->PixelsPerScanLine < info->HorizontalResolution || mode->FrameBufferBase == 0 ||
	    mode->FrameBufferSize < pitch * height) {
		return false;
	}

	switch (info->PixelFormat) {
	case 0:
		fmb->fb_format = BOOT_FB_FORMAT_RGB;
		break;
	case 1:
		fmb->fb_format = BOOT_FB_FORMAT_BGR;
		break;
	case 2:
		fmb->fb_format = BOOT_FB_FORMAT_MASK;
		break;
	case 3:
		fmb->fb_format = PixelBltOnly;
		return false;
	case 4:
		fmb->fb_format = PixelFormatMax;
		return false;
	default:
		return false;
	}
	fmb->fb_width = width;
	fmb->fb_height = height;
	fmb->fb_pitch = pitch;
	fmb->fb_addr = mode->FrameBufferBase;
	fmb->fb_size = mode->FrameBufferSize;
	fmb->fb_bpp = 32;

	return true;
}
