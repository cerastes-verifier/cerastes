#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int main(void)
{
  struct S *s = (struct S *)malloc(sizeof(struct S));
  if (s == NULL) {
    return 0;
  }
  s->x = 0;
  int *ip = &s->x;
  free(s);
  return *ip;
}
