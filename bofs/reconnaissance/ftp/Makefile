# FTP BOF - Full FTP Client
CC_X64 = x86_64-w64-mingw32-gcc
CC_X86 = i686-w64-mingw32-gcc
CFLAGS = -c -Wall -mno-red-zone -fno-stack-protector -fno-asynchronous-unwind-tables -ffreestanding -fno-builtin -fno-tree-loop-distribute-patterns -O2 -nostdlib
INCLUDE = -Iinclude
SRC = src/ftp.c
OUTPUT = ftp

all: x64 x86

x64:
	$(CC_X64) $(CFLAGS) $(INCLUDE) $(SRC) -o $(OUTPUT).x64.o

x86:
	$(CC_X86) $(CFLAGS) $(INCLUDE) $(SRC) -o $(OUTPUT).x86.o

clean:
	rm -f $(OUTPUT).x64.o $(OUTPUT).x86.o

.PHONY: all x64 x86 clean