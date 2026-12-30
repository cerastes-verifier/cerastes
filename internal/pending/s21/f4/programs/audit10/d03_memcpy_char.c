// d03_memcpy_char.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  char *data CERASTES_OWNING;
  char n;
};

int f(void)
{
  struct buf s = { NULL, 0 };
  char c = 5;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data == NULL) {
      s.data = (char *)malloc(1);
      if (s.data != NULL) {
        memcpy(s.data, &c, 1);
      }
    }
    s.n = 1;
    i = i + 1;
  }
  int r = 0;
  if (s.data != NULL) {
    r = *s.data;
  }
  free(s.data);
  s.data = NULL;

  return r;
}
