#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  size_t n = 2;
  struct A *v = (struct A *)malloc(n * sizeof(struct A));
  if (v == NULL) {
    return 0;
  }
  v[0].n = 0;
  v[1].n = 0;
  v[0].a[3] = 1;
  int r = v[1].n;
  free(v);
  return r;
}
