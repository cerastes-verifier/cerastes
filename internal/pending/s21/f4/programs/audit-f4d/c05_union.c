#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
union u { struct buf a; struct buf b; int k; };
int main(void)
{
  union u s = { { NULL, 0 } };
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    free(s.a.data);
    s.a.data = (int *)malloc(sizeof(int));
    s.b.data = NULL;
    i = i + 1;
  }
  return 0;
}
