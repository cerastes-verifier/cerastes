#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  struct A *s = (struct A *)malloc(sizeof(struct A));
  if (s == NULL) {
    return 0;
  }
  s->n = 0;
  free(s->a);
  return s->n;
}
