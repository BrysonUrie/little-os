#include "io_c.h"

int kmain() {
  serial_configure_com1();
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      char buf[7] = {'H', 'e', 'l', 'l', 'o', j + '0', '\n'};
      fprint(buf, 7, COM1, ERROR);
    }
  }
  return 0;
}
