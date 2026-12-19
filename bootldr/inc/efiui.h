#ifndef _EFIUI_H
#define _EFIUI_H

#include <stdint.h>

#define PIXEL_MASK 16

/* ============ Graphics Output Protocol (GOP) ============ */
typedef struct {
	uint32_t MaxMode;
	uint32_t Mode;
	void *Info; // EFI_GOP_MODE_INFO*
	uintn_t SizeOfInfo;
	uint64_t FrameBufferBase;
	uintn_t FrameBufferSize;
} EFI_GOP_MODE;

typedef struct {
	void *QueryMode;
	void *SetMode;
	void *Blt;
	EFI_GOP_MODE *Mode;
} EFI_GOP;
_Static_assert(offsetof(EFI_GOP, Mode) == 24);

/* Pixel format */
typedef enum {
	PixelRedGreenBlueReserved8BitPerColor,
	PixelBlueGreenRedReserved8BitPerColor,
	PixelBitMask,
	PixelBltOnly,
	PixelFormatMax
} EFI_GRAPHIC_PIXEL_FORMAT;

typedef struct {
	uint32_t Version;
	uint32_t HorizontalResolution;
	uint32_t VerticalResolution;
	EFI_GRAPHIC_PIXEL_FORMAT PixelFormat;
	uint8_t PixelInformation[PIXEL_MASK];
	uint32_t PixelsPerScanLine;
} EFI_GOP_MODE_INFO;

#endif // _EFIUI_H
