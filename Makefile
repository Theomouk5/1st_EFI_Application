CC = clang
LD = lld

CF = -ffreestanding -mno-red-zone -target x86_64-unknown-windows -I/usr/include/efi
LDF = -flavor link -subsystem:efi_application -entry:efi_main

SRCS = $(wildcard sources/*.c)
OBJS = $(patsubst sources/%.c, build/%.o, $(SRCS))
BIN = bin/bootx64.efi

all: $(BIN)

dev: all root OVMF.fd
	cp $(BIN) root/EFI/BOOT/BOOTX64.EFI
	qemu-system-x86_64 -drive if=pflash,format=raw,file=OVMF.fd -drive format=raw,file=fat:rw:root -net none

$(BIN): $(OBJS) | bin
	$(LD) $(LDF) $(OBJS) -out:$(BIN)

build/%.o: sources/%.c | build
	$(CC) $(CF) -c $< -o $@

root:
	mkdir -p root/EFI/BOOT

bin:
	mkdir -p bin

build:
	mkdir -p build

OVMF.fd:
	cp /usr/share/ovmf/OVMF.fd ./

clean:
	rm -rf build bin root OVMF.fd

.PHONY: all dev clean