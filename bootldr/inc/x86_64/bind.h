#ifndef EFI_X86_64_H
#define EFI_X86_64_H

#include <stdint.h>
#include <stddef.h>

/* ========== THE MAIN DATA TYPE OF UEFI BOOLOADER ========== */
#define EFI_PAGE_SIZE 4096
#define EFI_PAGE_SHIFT 12
#define EFI_SIZE_TO_PAGES(size) (((size) + EFI_PAGE_SIZE - 1) >> EFI_PAGE_SHIFT)

typedef int8_t boolean;
typedef uint8_t char8_t;
typedef uint16_t char16_t;
typedef uint64_t uintn_t;
typedef int64_t intn_t;
typedef uintn_t EFI_STATUS;
typedef void *EFI_HANDLE;
typedef void *EFI_EVENT;
typedef uint64_t EFI_LBA;
typedef uintn_t EFI_TPL;

#define EFIERROR(x) (0x8000000000000000 | x)
#define EFI_ERROR_MASK 0x8000000000000000
#define EFI_ERROR_OEM(x) (0xC000000000000000 | x)

#define BAD_POINTER 0xFBFBFBFBFBFBFBFB
#define MAX_ADDRESS 0xFFFFFFFFFFFFFFFF

#if defined(_MSC_VER)
#define HAVE_USE_MS_ABI 1
#elif defined(GNU_EFI_USE_MS_ABI)
#if (defined(__GNUC__) &&                                         \
     (__GNUC__ > 4 || (__GNUC__ == 4 && __GNUC_MINOR__ >= 7))) || \
	(defined(__clang__) &&                                    \
	 (__clang_major__ > 3 ||                                  \
	  (__clang_major__ == 3 && __clang_minor__ >= 2)))
#define HAVE_USE_MS_ABI 1
#else
#error Compiler is too old for GNU_EFI_USE_MS_ABI
#endif
#endif

#ifndef EFIAPI // Forces EFI calling conventions reguardless of compiler options
#ifdef _MSC_EXTENSIONS
#define EFIAPI __cdecl // Force C calling convention for Microsoft C compiler
#elif defined(HAVE_USE_MS_ABI)
// Force amd64/ms calling conventions.
#define EFIAPI __attribute__((ms_abi))
#else
#define EFIAPI // Substitute expresion to force C calling convention
#endif
#endif

#define EFI_SUCCESS 0
#define EFI_LOAD_ERROR (1 | (1ULL << 63))
#define EFI_INVALID_PARAMETER (2 | (1ULL << 63))
#define EFI_UNSUPPORTED (3 | (1ULL << 63))
#define EFI_BAD_BUFFER_SIZE (4 | (1ULL << 63))
#define EFI_BUFFER_TOO_SMALL (5 | (1ULL << 63))
#define EFI_NOT_READY (6 | (1ULL << 63))
#define EFI_DEVICE_ERROR (7 | (1ULL << 63))
#define EFI_WRITE_PROTECTED (8 | (1ULL << 63))
#define EFI_OUT_OF_RESOURCES (9 | (1ULL << 63))
#define EFI_NOT_FOUND (14 | (1ULL << 63))

#define EFI_ERROR(status) (((intn_t)(status)) < 0)

#endif
