# Variables
OBJECTS = loader.o kmain.o io_a.o io_c.o mem.o
CC = gcc
CFLAGS = -m32 -nostdlib -nostdinc -fno-builtin -fno-stack-protector \
         -nostartfiles -nodefaultlibs -Wall -Wextra -Werror -c
LDFLAGS = -T link.ld -melf_i386
AS = nasm
ASFLAGS = -f elf

# Targets

all: kernel.elf

kernel.elf: $(OBJECTS)
	ld $(LDFLAGS) $(OBJECTS) -o kernel.elf

os.iso: kernel.elf
	cp kernel.elf iso/boot/kernel.elf
	genisoimage -R                              \
                -b boot/grub/stage2_eltorito    \
                -no-emul-boot                   \
                -boot-load-size 4               \
                -A os                           \
                -input-charset utf8             \
                -quiet                          \
                -boot-info-table                \
                -o os.iso                       \
                iso

run: os.iso
	bochs -f bochsrc.txt -q

# Compile C files to object files
%.o: %.c
	$(CC) $(CFLAGS) $< -o $@

# Assemble assembly files to object files
%.o: %.s
	$(AS) $(ASFLAGS) $< -o $@

# Clean up generated files
clean:
	rm -rf *.o kernel.elf os.iso bochslog.txt com1.out

