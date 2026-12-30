// c02_struct_cast_store.c
#include <cerastes.h>
#include <stdlib.h>
#include <string.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
};
struct one { int v; };
int f(void)
{
  struct buf s = { NULL, 0 };

  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s.data == NULL) {
      s.data = (int *)malloc(sizeof(int));
      if (s.data != NULL) {
        ((struct one *)s.data)->v = 4;
      }
    }
    s.n = i;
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
