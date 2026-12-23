# ELD Kernel Image Format

Status: **Draft** — format version 1; not frozen; changes are allowed until the
first loader/kernel pair boots.

Date: 2026-12-23

Classification: Confidential

ELD stands for *Execution and Library Dust*. This document specifies the
on-disk format that the DUST-OS UEFI boot application reads and loads. The
boot contract (CPU entry state, stack, paging, and ownership of boot
information) is a separate decision and is tracked as D-1 in
[ARCHITECTURE.md](ARCHITECTURE.md).

---

## 1. Scope and relationship to ELF

ELF64 is the toolchain's build and debugging format. ELD is the deployment
format consumed by the bootloader. A host tool, `elf2eld`, converts a linked
ELF64 executable into an ELD image.

```text
kernel sources
    -> linker (ELF64)
kernel.elf
    -> elf2eld (host tool)
kernel.eld
    -> copied to the boot volume
\sys\kernel.eld
```

ELD is not an ELF file: it has no ELF header, section table, or ELF program
headers. It borrows ELF's program-header concepts: an entry address and a
table of loadable segments.

Format version 1 is deliberately small:

- one static executable kernel;
- x86-64 little-endian only;
- identity addressing (`vaddr == paddr`) for every segment;
- no dynamic linking, relocations, compression, signatures, or libraries.

`LIB` is reserved as a future file kind. A version 1 loader MUST reject it.
Debug information and symbol tables remain in `kernel.elf` and are not stored
in the ELD file.

## 2. Terms

- **Image**: a complete ELD file.
- **Producer**: `elf2eld`, or any tool that writes an ELD image.
- **Loader**: the DUST-OS UEFI boot application.
- **Kernel**: the entry point and segments loaded from the image.

## 3. Byte order and serialization

All multi-byte fields are unsigned little-endian integers. Field offsets in
this document are byte offsets from the start of the image. The on-disk layout
is defined by these offsets and sizes, not by C struct layout: producers and
loaders MUST serialize and deserialize field by field and MUST NOT write or
read a C struct directly.

The type names `u8`, `u16`, `u32`, and `u64` in this document mean 8-, 16-,
32-, and 64-bit unsigned integers.

`MUST`, `MUST NOT`, `SHOULD`, `SHOULD NOT`, and `MAY` are used as described in
RFC 2119.

## 4. Image layout

```text
offset 0x000  header (64 bytes)
offset 0x040  segment table (segment_count * 64 bytes)
              optional zero padding
              segment data, addressed by each segment's file_offset
```

The header starts at file offset 0 and is exactly 64 bytes. The segment table
starts at `segment_table_offset`, is 8-byte aligned, and contains exactly
`segment_count` entries of 64 bytes each. `segment_table_offset` MUST be at
least 64, and the segment table MUST fit completely inside the file without
arithmetic overflow. Segment data MAY be placed anywhere after the end of the
segment table; gaps are allowed and SHOULD be zero-filled by the producer.

## 5. Header

| Offset | Size | Type | Field | Version 1 definition |
| ---: | ---: | :--- | :--- | :--- |
| 0 | 8 | `u8[8]` | `magic` | ASCII `DUSTELD\0` (`44 55 53 54 45 4C 44 00`) |
| 8 | 4 | `u32` | `version` | `1` |
| 12 | 4 | `u32` | `header_size` | `64` |
| 16 | 4 | `u32` | `flags` | `0`; all bits reserved in version 1 |
| 20 | 2 | `u16` | `kind` | `1` = executable kernel; `2` = library, reserved |
| 22 | 2 | `u16` | `arch` | `1` = x86-64 |
| 24 | 8 | `u64` | `entry` | virtual address of the kernel entry point |
| 32 | 4 | `u32` | `segment_count` | number of segment table entries, 1 to 64 |
| 36 | 4 | `u32` | `segment_table_offset` | file offset of the segment table |
| 40 | 8 | `u64` | `image_size` | total size of the image in bytes |
| 48 | 4 | `u32` | `checksum` | `0` in version 1; reserved for a future algorithm |
| 52 | 4 | `u32` | `reserved0` | `0` |
| 56 | 8 | `u64` | `reserved1` | `0` |

Total header size: 64 bytes.

Constants for format version 1:

```text
ELD_HEADER_SIZE      64
ELD_SEGMENT_SIZE     64
ELD_MAX_SEGMENTS     64
ELD_VERSION          1
ELD_KIND_EXEC        1
ELD_KIND_LIB         2   (reserved; not loadable in version 1)
ELD_ARCH_X86_64      1
```

A version 1 loader MUST reject an image when any of the following is true:

- the magic is not exactly `DUSTELD\0`;
- `version` is not `ELD_VERSION` (`1`);
- `header_size` is not `64`;
- `flags` is not zero;
- `kind` is not `1`;
- `arch` is not `1`;
- `checksum`, `reserved0`, or `reserved1` is not zero;
- `image_size` is less than `ELD_HEADER_SIZE`, or does not equal the actual
  size of the file;
- `segment_count` is zero or greater than `ELD_MAX_SEGMENTS`;
- `segment_table_offset` is less than `ELD_HEADER_SIZE`, is not a multiple
  of 8, or the segment table end
  (`segment_table_offset + segment_count * ELD_SEGMENT_SIZE`) overflows or
  exceeds `image_size`.

## 6. Segment table entry

Each entry is 64 bytes.

| Offset | Size | Type | Field | Version 1 definition |
| ---: | ---: | :--- | :--- | :--- |
| 0 | 4 | `u32` | `flags` | bit 0 = read, bit 1 = write, bit 2 = execute; bits 3-31 MUST be zero |
| 4 | 4 | `u32` | `reserved0` | `0` |
| 8 | 8 | `u64` | `file_offset` | offset of segment data in the image |
| 16 | 8 | `u64` | `file_size` | number of bytes stored in the image |
| 24 | 8 | `u64` | `vaddr` | link-time virtual address |
| 32 | 8 | `u64` | `paddr` | physical load address |
| 40 | 8 | `u64` | `mem_size` | size of the segment in memory, including zero-filled tail |
| 48 | 8 | `u64` | `alignment` | required alignment; `0` or `1` means no requirement |
| 56 | 8 | `u64` | `reserved1` | `0` |

Segment flag constants:

```text
ELD_SEG_R   0x1
ELD_SEG_W   0x2
ELD_SEG_X   0x4
ELD_SEG_RWX 0x7
```

In format version 1, the R/W/X bits are metadata. The loader uses `ELD_SEG_X`
to validate the entry point, but it does not program page-level protections;
the firmware's identity mapping remains in effect at handoff. Page permissions
such as NX or write protection are enforced later, when the kernel owns its
page tables. Version 1 permits any `flags` combination that includes the read
bit, including `W | X`.

### 6.1 Segment rules

For every segment, a version 1 loader MUST verify:

- `flags` contains only bits 0, 1, and 2, and contains at least the read bit;
- `reserved0` and `reserved1` are zero;
- `mem_size` is greater than zero;
- `file_size` is less than or equal to `mem_size`;
- `file_offset + file_size` does not overflow and is less than or equal to
  `image_size`;
- if `file_size` is nonzero, the range
  `[file_offset, file_offset + file_size)` does not overlap
  `[0, segment_table_offset + segment_count * ELD_SEGMENT_SIZE)`;
- when `file_size` is zero, `file_offset` is less than or equal to
  `image_size`;
- `alignment` is zero, one, or a power of two; when it is greater than one,
  both `paddr` and `vaddr` are multiples of `alignment`;
- `vaddr` equals `paddr` (identity addressing in version 1);
- `paddr + mem_size` does not overflow.

The loader MUST also verify across the whole table:

- segment table entry arithmetic does not overflow;
- no two segments have overlapping memory ranges
  `[paddr, paddr + mem_size)`;
- no two segments have overlapping file data ranges when both `file_size`
  values are nonzero;
- `entry` lies inside `[vaddr, vaddr + mem_size)` of at least one segment
  whose flags include `ELD_SEG_X`;
- segment memory ranges do not overlap the loader image, the loader stack,
  `boot_info`, the memory map buffer, firmware tables, or any other region the
  loader must preserve.

A loader MUST NOT write segment data or jump to an image that fails any of
these checks. All validation of the header, segment table, and every segment
MUST complete before any segment byte is copied to memory and before control
is transferred.

Before copying, the loader MUST validate each destination range
`[paddr, paddr + mem_size)` against the UEFI memory map and MUST reject a
segment whose destination is firmware-reserved, unavailable, or owned by a
region the loader must preserve. The boot contract (D-1) defines which UEFI
memory types are acceptable for kernel segments.

### 6.2 Loading and zero-fill

For each segment, the loader copies `file_size` bytes from the image at
`file_offset` to physical address `paddr`. If `mem_size > file_size`, the
loader zeroes `[paddr + file_size, paddr + mem_size)` before transferring
control. A segment with `file_size == 0` is a zero-filled segment.

The loader MUST NOT write past `paddr + mem_size`. Destination validation is
required as described in Section 6.1.

## 7. ELF to ELD conversion

`elf2eld` is a host tool, not part of the bootloader. Its input MUST be a
static ELF64 executable that satisfies all of the following:

- `ELFCLASS64`, little-endian (`ELFDATA2LSB`);
- `e_machine` is `EM_X86_64`;
- `e_type` is `ET_EXEC`;
- the ELF header and program header table are well formed: `e_ehsize` is at
  least 64, `e_phentsize` is 56, and
  `e_phoff + e_phnum * e_phentsize` neither overflows nor extends past the end
  of the input file;
- no `PT_INTERP`, `PT_DYNAMIC`, or `PT_TLS` program header;
- no runtime relocation requirement;
- every `PT_LOAD` segment has `p_offset + p_filesz` within the input file when
  `p_filesz` is nonzero, without arithmetic overflow;
- every `PT_LOAD` segment has the `PF_R` flag and uses only `PF_R`, `PF_W`, and
  `PF_X`.

The converter copies only `PT_LOAD` program headers, preserving their order.
Field mapping:

| ELF64 | ELD |
| :--- | :--- |
| `e_entry` | header `entry` |
| `p_flags` `PF_R` | segment `ELD_SEG_R` |
| `p_flags` `PF_W` | segment `ELD_SEG_W` |
| `p_flags` `PF_X` | segment `ELD_SEG_X` |
| `p_filesz` | segment `file_size` |
| `p_vaddr` | segment `vaddr` |
| `p_paddr` | segment `paddr` |
| `p_memsz` | segment `mem_size` |
| `p_align` | segment `alignment` |

`p_offset` is the source offset in `kernel.elf`; it is not copied to the ELD
segment entry. The converter reads `file_size` bytes from `p_offset` in the
input ELF and assigns each ELD segment's `file_offset` in the output file
according to Section 7.1.

ELF segment flags and ELD segment flags do not use the same bit positions;
the converter MUST map them explicitly.

The converter MUST reject an ELF input when:

- it has no `PT_LOAD` segments, or more than `ELD_MAX_SEGMENTS` of them;
- the ELF header or program header table is malformed, or a `PT_LOAD`
  segment's file range lies outside the input file;
- a `PT_LOAD` segment lacks `PF_R` or uses unknown flag bits;
- `p_filesz > p_memsz`;
- `p_vaddr != p_paddr` (version 1 identity rule);
- `p_align` is not zero, one, or a power of two;
- the ELF entry point is not inside an executable `PT_LOAD` segment;
- the resulting segments fail any rule in Section 6.1.

The converter MUST ensure that BSS is represented by a `PT_LOAD` segment with
`p_memsz > p_filesz`. A linker script that omits BSS from `PT_LOAD` produces an
invalid ELD input.

### 7.1 Output layout

The converter MUST write the header at offset 0 and the segment table at
offset 64, preserving the input `PT_LOAD` order. Segment data follows the table
in that same order, with each non-empty segment starting at the next 8-byte
aligned offset at or after the current end of output. A segment with
`file_size == 0` occupies no file bytes. Every alignment gap MUST be
zero-filled, and `image_size` MUST equal the end of the file data. For a
zero-size segment, `file_offset` is the current output end offset and MUST
satisfy Section 6.1. Output MUST be deterministic for the same input.

## 8. Deployment path

The kernel image is stored on the boot volume as:

```text
\sys\kernel.eld
```

UEFI file paths use `\` as the separator. The loader MUST resolve the path
relative to the volume that contains the boot application (for example
through the loaded-image device handle), not through a hard-coded `fs0:` name.
FAT directory names are case-insensitive, but producers and documentation use
lowercase `sys` and `kernel.eld`.

The loader remains `\EFI\BOOT\BOOTX64.EFI`. An example boot volume layout is:

```text
\EFI\BOOT\BOOTX64.EFI
\sys\kernel.eld
```

## 9. Versioning and future extensions

The format version is the single integer in the header. A version 1 loader
MUST accept only `version == 1` and reject every other value. Any change to
the on-disk layout, field meaning, or validation rules that an existing loader
could misinterpret MUST increment `version` and update this document before
code changes land. Editorial clarifications that do not change the bytes on
disk do not change the version.

Reserved fields MUST be zero in version 1, and a version 1 loader rejects
nonzero reserved fields. A future version may assign meaning to a reserved
field or enable a header or segment flag bit; because `version` changes,
version 1 loaders reject such images by version instead of guessing.

Future extensions are expected to include:

- `kind = LIB` for loadable modules or libraries;
- relocation and symbol metadata;
- image checksums or signatures with a specified algorithm;
- compressed segments;
- higher-half kernels with `vaddr != paddr` and page-table setup by the
  loader.

None of these extensions are part of version 1. A version 1 loader rejects
`LIB` and unknown flags rather than guessing.

## 10. Open items

- **Boot contract (D-1):** `entry` gives only an address. The register state,
  stack, interrupt state, paging state, and handling of `boot_info` at entry
  still need to be written in the boot contract.
- **Checksum:** version 1 requires `checksum` to be zero. An algorithm and
  coverage (for example, whether the checksum field itself is zeroed) must be
  specified before enabling it.
- **Higher-half addressing:** version 1 requires `vaddr == paddr`. Supporting a
  higher-half kernel needs a versioned rule for page tables and physical
  versus virtual entry.
- **Entry placement:** version 1 accepts `entry` anywhere in an executable
  segment's memory range, including its zero-filled tail. Decide whether a
  later version must require `entry` to lie in file-backed bytes
  (`[vaddr, vaddr + file_size)`).
- **Library kind:** `kind = 2` is reserved but has no defined semantics yet.
- **Tooling:** `elf2eld` and a small ELD inspection tool are not implemented
  yet.

## 11. Rationale

Using ELF as the build format keeps the existing linker and debugging tools
usable. Using a small ELD container for boot gives the bootloader a strict,
bounded parser and leaves room for DUST-OS-specific features later. The format
itself does not make the system faster than another operating system; it is a
controlled interface that makes the boot path easier to validate and evolve.
