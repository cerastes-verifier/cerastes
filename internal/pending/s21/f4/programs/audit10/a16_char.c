// a16_char.c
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
  s.data = (char *)malloc(1);
  if (s.data != NULL) {
    *s.data = 1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data != NULL) {
      s.n = *s.data;
      free(s.data);
      s.data = NULL;
    }
    struct buf u = { NULL, 0 };
    u.data = (char *)malloc(1);
    u.n = 'a';
    free(u.data);
    u.data = NULL;
    i = i + 1;
  }
  int r = 0;
  r = s.n;
  free(s.data);
  s.data = NULL;

  return r;
}
