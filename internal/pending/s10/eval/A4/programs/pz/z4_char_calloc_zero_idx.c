#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct S { int x; int y; };

int f(size_t n)
{
  char *p = (char *)calloc(n, 1);
  if (p == NULL) {
    return 0;
  }
  int r = p[0];
  free(p);
  return r;
}
int main(void)
{
  return f(0);
}
