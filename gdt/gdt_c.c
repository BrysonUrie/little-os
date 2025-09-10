#include "gdt_c.h"
#include <stdlib.h>

struct gdt_desc *setup_gdt() {
  struct gdt_desc *table;
  int size = 3;

  table = (gdt_desc *)malloc(3);
  return table;
}
