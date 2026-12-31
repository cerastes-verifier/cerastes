// a callee that never returns, inlined forms
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
int stop(int i) CERASTES_REQUIRES(i >= 0) CERASTES_ENSURES(r, r == i + 7 && r == i + 8)
{
  CERASTES_INVARIANT(i >= 0) CERASTES_DECREASES(i) while (1) { i = i; }
}
int main(void)
{
  struct buf s = { NULL, 0 };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i < 2) {
      if (s.data == NULL) { s.data = (int *)malloc(sizeof(int)); if (s.data != NULL) { *s.data = 1; } } else { s.n = *s.data; }
      i = i + 1;
      continue;
    }
    free(s.data);
    s.data = (int *)malloc(sizeof(int));
    s.n = stop(i);
    i = i + 1;
  }
  free(s.data);
  s.data = NULL;
  return 0;
}
