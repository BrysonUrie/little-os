#ifndef INCLUDE_GDT_R
#define INCLUDE_GDT_R

#include "gdt_c.h"

extern void load_gdt(unsigned int addr);
extern void load_data();
extern void load_code();

#endif // !INCLUDE_GDT_R
