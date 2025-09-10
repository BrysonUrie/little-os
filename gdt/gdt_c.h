#ifndef INCLUDE_GDT_C
#define INCLUDE_GDT_C

#include <sys/types.h>
struct gdt_desc {
  u_int16_t limit_low;
  u_int16_t base_low;
  u_int8_t base_mid;
  u_int8_t seg_type : 4;
  u_int8_t desc_type : 1;
  u_int8_t descr_priv_lvl : 2;
  u_int8_t segment_present : 1;
  u_int8_t limit_high : 4;
  u_int8_t sys_soft : 1;
  u_int8_t is_64 : 1;
  u_int8_t op_size : 1; // Always 1
  u_int8_t granularity : 1;
  u_int8_t base_high;
} __attribute__((packed));

struct gdt {
  unsigned int address;
  unsigned short size;
} __attribute__((packed));

struct gdt_desc *setup_gdt();

#endif // !INCLUDE_GDT_C
