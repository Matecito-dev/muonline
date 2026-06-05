set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR X86)
set(CMAKE_SIZEOF_VOID_P 4 CACHE INTERNAL "Pointer size" FORCE)

# Prevent host headers from leaking into MinGW cross-compilation
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

# MinGW sysroot (headers + libs)
set(CMAKE_SYSROOT /usr/i686-w64-mingw32)

message(STATUS "x86 Toolchain: MinGW 32-bit Windows cross-compilation (sysroot=${CMAKE_SYSROOT})")
