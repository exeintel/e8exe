# e8exe - File Metadata Editor

## Description

e8exe is a utility for modifying file metadata on Windows systems. It allows you to change both file system attributes and embedded metadata for various file types.

**Developer:** ExEintel  
**Version:** 1.0.0  
**Platform:** Windows

## Features

### File System Attributes (any file)
- File path
- File name
- Extension
- Creation date
- Modification date
- Last access date
- Read-only attribute
- Hidden attribute
- Archive attribute
- Indexed attribute (allow/disallow search indexing)
- Compressed attribute (NTFS compression)
- Company

### Image Metadata (JPG, PNG)
- Title
- Author
- Tags
- Comment
- Rating (1-5 stars)

### Audio Metadata (MP3, WAV)
- Track title
- Artist
- Album
- Genre
- Track number

### Video Metadata (MP4, AVI)
- Title
- Director
- Release year
- Rating

### Document Metadata (DOCX, XLSX, PDF)
- Title
- Subject
- Keywords
- Comments
- Company

### Any File (Details tab)
- Description
- Tags (stored in NTFS alternate streams)

## Installation

1. Download `e8exe32.exe` or `e8exe64.exe` depending on your system
2. Place the executable in your desired directory
3. Configure `config.ini` with your settings
4. Run the program from command line

## Usage

```bash
e8exe [options] <config_file>
```

### Options

- `-h, --help` - Show help message
- `-v, --version` - Show version information
- `-f <file>` - Specify target file
- `-c <config>` - Specify config file (default: config.ini)

### Examples

```bash
e8exe -f image.jpg
e8exe -c myconfig.ini -f document.pdf
e8exe -f "C:\Users\name\file.mp3"
```

## Configuration

Edit `config.ini` to set the desired metadata values. Each section corresponds to a different type of metadata:

- `[FileSystem]` - Basic file attributes
- `[Image]` - Image metadata
- `[Audio]` - Audio metadata
- `[Video]` - Video metadata
- `[Document]` - Document metadata
- `[AnyFile]` - General file metadata

Lines starting with `;` or `#` are comments.

## Building from Source

### Requirements
- Windows SDK
- C compiler (MinGW-w64 or MSVC)

### Compile 32-bit version:
```bash
gcc -o e8exe32.exe main.c -lOle32 -lPropsys -luuid
```

### Compile 64-bit version:
```bash
gcc -o e8exe64.exe main.c -lOle32 -lPropsys -luuid
```

## License

This software is developed by ExEintel.

## Support

For issues and questions, please refer to Readme.txt for technical documentation.
