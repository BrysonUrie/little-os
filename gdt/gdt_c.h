#ifndef INCLUDE_GDT_C
#define INCLUDE_GDT_C

#include <sys/types.h>

#define GDT_SIZE 3

struct GDTEntry {
  u_int16_t limit_low;  // Lower bytes of limit
  u_int16_t base_low;   // Lower bytes of base
  u_int8_t base_mid;    // Mid bytes of base
  u_int8_t access;      // Access bits
  u_int8_t granularity; // Granularity bits
  u_int8_t base_high;   // High bytes of the base
} __attribute__((packed));

struct GDTPtr {
  unsigned int address;
  unsigned short size;
} __attribute__((packed));

void setup_gdt();

void set_gdt_entry(struct GDTEntry *entry, u_int32_t base, u_int32_t limit,
                   u_int8_t access, u_int8_t gran);

#endif // !INCLUDE_GDT_C
