global loader                   ; the entry symbol for ELF

KERNAL_STACK_SIZE equ 4096
MAGIC_NUMBER equ 0x1BADB002     ; define the magic number constant
FLAGS        equ 0x0            ; multiboot flags
CHECKSUM     equ -MAGIC_NUMBER  ; calculate the checksum
                                ; (magic number + checksum + flags should equal 0)K
                            
section .bss
align 4
kernal_stack:
    resb KERNAL_STACK_SIZE


section .text                  ; start of the text (code) section
align 4                         ; the code must be 4 byte aligned
extern kmain
loader:                         ; the loader label (defined as entry point in linker script)
    dd MAGIC_NUMBER             ; write the magic number to the machine code,
    dd FLAGS                    ; the flags,
    dd CHECKSUM                 ; and the checksum
    mov esp, kernal_stack + KERNAL_STACK_SIZE
    call kmain
