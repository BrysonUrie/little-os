#include "io_c.h"

int kmain() {
  serial_configure_com1();
  for (int i = 0; i < 100; i++) {
    int j = i % 10;
    char buf[7] = {'H', 'e', 'l', 'l', 'o', j + '0', '\n'};
    fprint(buf, 7, FB, ERROR);
  }
  return 0;
}
