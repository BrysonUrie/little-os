global load_gdt

load_gdt:
    mov eax, [esp+4]
    lgdt [eax]

load_data:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov ss, ax

load_code:
    jmp 0x08:flush_cs

flush_cs:
