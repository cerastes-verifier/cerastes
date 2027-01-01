#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct S { int x; int y; };
struct A { int a[2]; int n; };
struct buf { int *data CERASTES_OWNING; int n; };

int f(size_t n)
{
  char *p = (char *)malloc((n + 1) * sizeof(char));
  if (p == NULL) {
    return 0;
  }
  p[n] = 7;
  int r = p[n];
  free(p);
  return r;
}
int main(void)
{
  return f((size_t)-1) == 7 ? 0 : 1;
}
