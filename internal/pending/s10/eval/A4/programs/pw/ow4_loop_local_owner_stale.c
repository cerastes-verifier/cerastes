#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2)
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    struct buf b;
    if (i == 0) {
      b.data = (int *)malloc(sizeof(int));
      b.n = 0;
    }
    free(b.data);
    i++;
  }
  return 0;
}
