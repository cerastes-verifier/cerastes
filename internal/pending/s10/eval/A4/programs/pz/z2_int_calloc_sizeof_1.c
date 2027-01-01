#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct S { int x; int y; };

int main(void)
{
  int *p = (int *)calloc(sizeof(int), 1);
  if (p == NULL) {
    return 0;
  }
  p[3] = 1;
  int r = p[3];
  free(p);
  return r == 1 ? 0 : 1;
}
