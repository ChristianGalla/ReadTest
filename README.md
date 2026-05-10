# Read test

This is a test program for reading files.
Goal is to investigate the behaviour of different APIs available in C / C++ when reading cloud only files from a OneDrive folder on Windows.

## Currently covered APIs
- Microsoft POSIX (_open, _lseek, _read)
- stdio (fopen, fseek, fread)
- ifstream (open, seekg, >>)

## Test environment

- Windows 11 Pro 10.0.26200 Build 26200
- OneDrive: Build 26.070.0414.0001 (64-Bit)
- Visual Studio 2026 Community April 2026 18.5.2
- Windows SDK version: Windows 10.0 SDK (latest)
- Platform toolset: v145 for Microsoft C++ Build Tools
- C++ language standard: ISO C\+\+20 Standard (/std:c\+\+20)
- Test date: 2026-05-10 

## Test results

For all tests it was first ensured, that the file is only available in the cloud and not synced locally.

### OneDrive is running, syncing is enabled, internet is connected, local file space is available and writable

All APIs are able to read the file like any other local file without any issues.
The file is downloaded from the cloud and then read.
From program perspective it looks like the file is read from a slow disk.

### OneDrive is running but syncing is paused

All APIs are able to get the file size, but they fail to read the file content.

### The OneDrive is running and syncing enabled but there is no internet connection

All APIs are able to get the file size, but they fail to read the file content.

### The OneDrive app is closed

All APIs are able to get the file size, but they fail to read the file content.
