#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct S { int x; int y; };

int f(size_t n)
{
  char *p = (char *)malloc(n);
  if (p == NULL) {
    return 0;
  }
  p[0] = 1;
  int r = p[0];
  free(p);
  return r;
}
int main(void)
{
  return f(0) == 1 ? 0 : 1;
}
