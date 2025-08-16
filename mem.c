#include "mem.h"

void memmove(void *src, void *dest, unsigned long n) {
  const unsigned char *s = src;
  unsigned char *d = dest;

  if (d < s) {
    for (unsigned long i = 0; i < n; i++)
      d[i] = s[i];
  } else {
    for (unsigned long i = n; i != 0; i--)
      d[i - 1] = s[i - 1];
  }
};
