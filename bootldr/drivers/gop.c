// SPDX-License-Identifier: LicenseRef-Dust-OS-Proprietary
/*
 * Copyright (c) 2026 devennw. All Right Reserved. Confidential
 */

#include <efi.h>
#include <stdint.h>
#include <stddef.h>
#include <sys/bootinfo.h>
#include <drivers/gop.h>

#define BITS_PER_PIXEL 32L

static EFI_GUID guid = { .data1 = 0x9042a9de,
			 .data2 = 0x23dc,
			 .data3 = 0x4a38,
			 .data4 = { 0x96, 0xfb, 0x7a, 0xde, 0xd0, 0x80, 0x51, 0x6a } };

static bool verified_data(EFI_GOP_MODE *mode, EFI_GOP_MODE_INFO *info)
{
	if (mode->SizeOfInfo < sizeof(EFI_GOP_MODE_INFO) || info->HorizontalResolution == 0 ||
	    info->VerticalResolution == 0) {
		return false;
	}
	uint64_t pitch = info->PixelsPerScanLine * 4;
	uint64_t height = info->VerticalResolution;

	if (info->PixelsPerScanLine < info->HorizontalResolution || mode->FrameBufferBase == 0 ||
	    mode->FrameBufferSize < pitch * height) {
		return false;
	}
	return true;
}

static bool format_pixel(EFI_GOP_MODE_INFO *info, framebuffer *fb)
{
	switch (info->PixelFormat) {
	case 0:
		fb->fb_format = BOOT_FB_FORMAT_RGB;
		break;
	case 1:
		fb->fb_format = BOOT_FB_FORMAT_BGR;
		break;
	default:
		return false;
	}
	return true;
}

bool gop_data(EFI_BOOT_SERVICES *bs, framebuffer *fmb)
{
	if (bs == NULL || fmb == NULL) {
		return false;
	}

	void *interface = nullptr;
	EFI_STATUS protocol = bs->LocateProtocol(&guid, NULL, &interface);
	if (protocol != EFI_SUCCESS || interface == NULL)
		return false;

	EFI_GOP *gop = (EFI_GOP *)interface;
	if (gop->Mode == NULL)
		return false;

	EFI_GOP_MODE *mode = (EFI_GOP_MODE *)gop->Mode;
	if (mode->Info == NULL) {
		return false;
	}
	EFI_GOP_MODE_INFO *info = (EFI_GOP_MODE_INFO *)mode->Info;

	uint64_t pitch = info->PixelsPerScanLine * 4;
	uint64_t addr = mode->FrameBufferBase;
	uint64_t size = mode->FrameBufferSize;
	uint64_t width = info->HorizontalResolution;
	uint64_t height = info->VerticalResolution;

	if (!verified_data(mode, info))
		return false;

	if (!format_pixel(info, fmb))
		return false;

	fmb->fb_addr = addr;
	fmb->fb_size = size;
	fmb->fb_width = width;
	fmb->fb_height = height;
	fmb->fb_bpp = BITS_PER_PIXEL;
	fmb->fb_pitch = pitch;

	return true;
}
