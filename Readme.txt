e8exe - Technical Documentation
================================

Developer: ExEintel
Version: 1.0.0
Platform: Windows (NTFS)

1. ARCHITECTURE
----------------

e8exe is a command-line utility written in C that modifies file metadata
using Windows API and Property System.

Components:
  - main.c       : Core application source code
  - config.ini   : Configuration file
  - e8exe32.exe  : 32-bit compiled binary
  - e8exe64.exe  : 64-bit compiled binary

2. DEPENDENCIES
---------------

Windows APIs used:
  - Kernel32.dll   : File attribute manipulation
  - Shell32.dll    : Property system access
  - Ole32.dll      : COM initialization
  - Propsys.dll    : Property store access
  - shobjidl.h     : Shell interfaces
  - propkey.h      : Property keys

Linker flags required:
  - -lOle32
  - -lPropsys
  - -luuid

3. CONFIGURATION FILE FORMAT
----------------------------

The config.ini file uses standard INI format:

  [SectionName]
  key=value

Sections:
  [FileSystem]  : File system attributes
  [Image]       : Image file metadata
  [Audio]       : Audio file metadata
  [Video]       : Video file metadata
  [Document]    : Document metadata
  [AnyFile]     : General file metadata

Comments start with ';' or '#'.

4. FILE SYSTEM ATTRIBUTES
-------------------------

Implemented via SetFileAttributes() API:

  FILE_ATTRIBUTE_READONLY   (0x1)
  FILE_ATTRIBUTE_HIDDEN     (0x2)
  FILE_ATTRIBUTE_ARCHIVE    (0x20)
  FILE_ATTRIBUTE_COMPRESSED (0x800)

File dates modified via SetFileTime() API.

5. EMBEDDED METADATA
--------------------

Accesses property system via:

  IPropertyStore interface
  PKEY_* property keys from propkey.h

Supported formats:
  - Images: JPG, PNG, JPEG
  - Audio: MP3, WAV
  - Video: MP4, AVI
  - Documents: DOCX, XLSX, PDF

6. NTFS ALTERNATE DATA STREAMS
------------------------------

For files without native metadata support, tags and descriptions
are stored in NTFS alternate data streams:

  filename:streamname:$DATA

7. ERROR HANDLING
-----------------

Returns 0 on success, 1 on error.
Error messages printed to stdout.

8. LIMITATIONS
--------------

- Windows only (requires NTFS for some features)
- Some metadata requires specific file type support
- Property system may not be available on older Windows versions
- Administrative privileges may be required for some operations

9. COMPILATION
--------------

MinGW-w64:
  32-bit: i686-w64-mingw32-gcc -o e8exe32.exe main.c -lOle32 -lPropsys -luuid
  64-bit: x86_64-w64-mingw32-gcc -o e8exe64.exe main.c -lOle32 -lPropsys -luuid

MSVC:
  32-bit: cl main.c Ole32.lib Propsys.lib
  64-bit: cl main.c Ole32.lib Propsys.lib /MACHINE:x64

10. CHANGELOG
-------------

v1.0.0 (2026-05-02)
  - Initial release
  - File system attribute modification
  - Basic metadata editing framework
  - Config file support
