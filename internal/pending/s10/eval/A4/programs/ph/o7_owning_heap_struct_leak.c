#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  struct buf *v = (struct buf *)malloc(sizeof(struct buf));
  if (v == NULL) {
    return 0;
  }
  v->n = 0;
  v->data = (int *)malloc(sizeof(int));
  free(v);
  return 0;
}
