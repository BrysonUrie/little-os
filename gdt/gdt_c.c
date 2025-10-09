#include "gdt_c.h"
#include "gdt_a.h"

struct GDTEntry gdt[GDT_SIZE];
struct GDTPtr gdt_ptr;

const u_int32_t EXECUTE_READ = 0x9A;
const u_int32_t READ_WRITE = 0x9A;
const u_int32_t DEFAULT_GRANULARITY = 0xCF;

void setup_gdt() {
  set_gdt_entry(&gdt[0], 0, 0, 0x00, 0x00);
  set_gdt_entry(&gdt[1], 0x0, 0xFFFFFFFF, EXECUTE_READ, DEFAULT_GRANULARITY);
  set_gdt_entry(&gdt[2], 0x0, 0xFFFFFFFF, READ_WRITE, DEFAULT_GRANULARITY);
  load_gdt((unsigned int)&gdt_ptr);
  load_code();
  load_data();
}

void set_gdt_entry(struct GDTEntry *entry, u_int32_t base, u_int32_t limit,
                   u_int8_t access, u_int8_t gran) {
  entry->limit_low = limit & 0xFFFF;
  entry->base_low = base & 0xFFFF;
  entry->base_mid = (base >> 16) & 0xFF;
  entry->access = access;
  entry->granularity = (limit >> 16) & 0x0F; // limit high nibble
  entry->granularity |= gran & 0xF0;         // granularity flags (high nibble)
  entry->base_high = (base >> 24) & 0xFF;
}
