# FTP BOF

A Cobalt Strike Beacon Object File (BOF) that provides FTP client functionality for reconnaissance and file transfer operations.

## Overview

This BOF implements a full-featured FTP client using the Windows WinINet API. It allows operators to connect to FTP servers, list directories, download files, and upload files directly from Beacon memory without spawning external processes.

## Category

**Reconnaissance** - FTP enumeration and file retrieval

## Features

- List directory contents (`dir`)
- Download files from FTP server (`wget`)
- Upload files to FTP server (`put`)
- Support for subdirectory navigation
- Passive FTP mode for firewall compatibility
- Clean formatted output using Beacon Format API
- Supports both x64 and x86 Beacon sessions

## Usage

```
ftp <server> <username> <password> <command> [arg1] [arg2]
```

### Commands

| Command | Description | Arguments |
|---------|-------------|-----------|
| `dir` | List directory contents | `[subdirectory]` (optional) |
| `wget` | Download a file | `<remote_file> [local_file]` |
| `put` | Upload a file | `<local_file> [remote_file]` |

### Command Examples

#### List Directory

```bash
# List root directory
beacon> ftp 10.129.17.79 anonymous anonymous dir

# List subdirectory
beacon> ftp 10.129.17.79 anonymous anonymous dir aspnet_client

# List nested directory
beacon> ftp 10.129.17.79 anonymous anonymous dir aspnet_client/system_web
```

#### Download File (wget)

```bash
# Download with same filename
beacon> ftp 10.129.17.79 anonymous anonymous wget iisstart.htm

# Download with different local filename
beacon> ftp 10.129.17.79 anonymous anonymous wget remote.txt local.txt

# Download from subdirectory
beacon> ftp 10.129.17.79 anonymous anonymous wget docs/secret.txt
```

#### Upload File (put)

```bash
# Upload with same filename
beacon> ftp 10.129.17.79 anonymous anonymous put localfile.txt

# Upload with different remote filename
beacon> ftp 10.129.17.79 anonymous anonymous put localfile.txt remote.txt
```

### Expected Output

#### Directory Listing

```
[*] Running FTP BOF against: 10.129.17.79
aspnet_client         <DIR>
iisstart.htm          689 bytes
welcome.png           184946 bytes
Total: 3 items
```

#### Download Success

```
[*] Running FTP BOF against: 10.129.17.79
[*] Downloading: iisstart.htm - iisstart.htm
[+] Downloaded successfully: iisstart.htm
```

#### Upload Success

```
[*] Running FTP BOF against: 10.129.17.79
[*] Uploading: localfile.txt - localfile.txt
[+] Uploaded successfully: localfile.txt
```

## File Structure

```
bofs/reconnaissance/ftp/
├── src/
│   └── ftp.c                 # BOF source code
├── include/
│   └── beacon.h              # Cobalt Strike Beacon API header
├── ftp.x64.o                 # Compiled 64-bit BOF
├── ftp.x86.o                 # Compiled 32-bit BOF
├── execute.cna               # Aggressor Script
├── Makefile                  # Build automation
└── README.md                 # Documentation
```

## Build Instructions

### Linux (Cross-compile with MinGW)

```bash
# Install MinGW if not already installed
sudo apt update
sudo apt install mingw-w64 build-essential

# Build both x64 and x86
make

# Build only x64
make x64

# Build only x86
make x86

# Clean build artifacts
make clean
```

### Manual Compilation

```bash
# Compile x64
x86_64-w64-mingw32-gcc -c src/ftp.c -o ftp.x64.o -Iinclude -Wall -mno-red-zone -fno-stack-protector -fno-asynchronous-unwind-tables -ffreestanding -fno-builtin -fno-tree-loop-distribute-patterns -O2 -nostdlib

# Compile x86
i686-w64-mingw32-gcc -c src/ftp.c -o ftp.x86.o -Iinclude -Wall -fno-stack-protector -fno-asynchronous-unwind-tables -ffreestanding -fno-builtin -fno-tree-loop-distribute-patterns -O2 -nostdlib
```

### Windows (Visual Studio)

```cmd
# Open Developer Command Prompt for VS

# x64
cl.exe /c /GS- /Iinclude src\ftp.c /Foftp.x64.obj

# x86
cl.exe /c /GS- /Iinclude /arch:IA32 src\ftp.c /Foftp.x86.obj
```

## Architecture Support

| Architecture | File | Beacon Session |
|--------------|------|----------------|
| x64 | `ftp.x64.o` | 64-bit Beacon |
| x86 | `ftp.x86.o` | 32-bit Beacon |

The Aggressor script automatically detects the session architecture and loads the appropriate BOF.

## Technical Details

### Dynamic Function Resolution (DFR)

All Windows APIs are resolved dynamically using the `LIBRARY$Function` convention:

- `WININET$InternetOpenW` - Initialize WinINet session
- `WININET$InternetConnectW` - Connect to FTP server
- `WININET$FtpFindFirstFileW` - Start directory listing
- `WININET$InternetFindNextFileW` - Get next file in listing
- `WININET$FtpGetFileW` - Download file
- `WININET$FtpPutFileW` - Upload file
- `WININET$FtpSetCurrentDirectoryW` - Change directory
- `WININET$FtpGetCurrentDirectoryW` - Get current directory
- `WININET$InternetCloseHandle` - Clean up handles
- `KERNEL32$GetLastError` - Get error codes

### Passive Mode

The BOF uses `INTERNET_FLAG_PASSIVE` for FTP connections. Passive mode is more firewall-friendly as the client initiates the data connection, unlike active mode where the server initiates it.

### Wide String Conversion

WinINet API functions expect Wide strings (`wchar_t*`). The BOF uses a custom `ToWideChar()` function to convert ASCII strings from Beacon arguments to Wide strings.

### Format Buffer

The BOF uses the Beacon Format API (`formatp`) to build clean, single-output messages for directory listings instead of sending multiple fragmented messages.

## OPSEC Considerations

- **No Disk Access**: BOF runs entirely in memory
- **No Child Processes**: Single-threaded, in-process execution
- **No External Dependencies**: Uses built-in Windows WinINet API
- **Dynamic Resolution**: All APIs resolved at runtime
- **Minimal Footprint**: Only necessary APIs used

## Troubleshooting

### "Could not open BOF file"

Ensure `ftp.x64.o` and `ftp.x86.o` are in the same directory as `execute.cna`.

### "InternetConnect failed"

- Verify the FTP server is reachable
- Check if the credentials are correct
- Ensure the server supports passive FTP mode

### "Download failed"

- Verify the file exists on the server
- Check write permissions in the local directory
- Check if the file is already open or locked

### "Failed to change directory"

- Verify the subdirectory exists
- Check if the path is case-sensitive
- Ensure the user has permissions to access the directory

## Author

Udayveer aka (Vax)

## License

For authorized penetration testing and red team operations only.

## References

- [Cobalt Strike BOF Documentation](https://hstechdocs.helpsystems.com/manuals/cobaltstrike/current/userguide/content/topics/beacon-object-files_main.htm)
- [WinINet API Documentation](https://learn.microsoft.com/en-us/windows/win32/wininet/wininet-reference)
- [FTP Sessions Documentation](https://learn.microsoft.com/en-us/windows/win32/wininet/ftp-sessions)
