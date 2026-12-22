project(BOOTX64 LANGUAGES C)

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME} PRIVATE
      src/efi.c
      lib/fmt.c
      lib/acpi.c
      drivers/gop.c
      drivers/serial.c
      src/sys/handoff.c
      src/mm/mmap.c
)

target_include_directories(${PROJECT_NAME} PRIVATE
      ${CMAKE_CURRENT_SOURCE_DIR}
      ${CMAKE_CURRENT_SOURCE_DIR}/inc
      ${CMAKE_CURRENT_SOURCE_DIR}/src
      ${CMAKE_CURRENT_SOURCE_DIR}/..
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
      GNU_EFI_USE_MS_ABI
)

target_compile_options(${PROJECT_NAME} PRIVATE
      -Wall
      -Wextra
      -Werror
      -Wpedantic
      -ffreestanding
      -O3
      -g
      -mno-red-zone
      -fno-stack-protector
)

target_link_options(${PROJECT_NAME} PRIVATE
      -nostdlib
      -Wl,--subsystem,10
      -Wl,-e,efi_main
      -Wl,--no-insert-timestamp
)

set_target_properties(${PROJECT_NAME} PROPERTIES
      C_STANDARD 23
      C_STANDARD_REQUIRED ON
      C_EXTENSIONS OFF
)
