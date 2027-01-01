#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  size_t n = 2;
  struct buf *v = (struct buf *)malloc(n * sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  v[0].n = 0;
  v[1].n = 0;
  v[1].data = NULL;
  v[0].data = (int *)malloc(sizeof(int));
  free(v);
  return 0;
}
