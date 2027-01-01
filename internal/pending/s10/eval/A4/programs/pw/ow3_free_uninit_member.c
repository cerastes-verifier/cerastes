#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  struct buf b;
  b.n = 0;
  free(b.data);
  return 0;
}
