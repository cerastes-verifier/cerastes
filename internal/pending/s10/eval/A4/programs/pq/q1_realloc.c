#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct A { int a[2]; int n; };

int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 0;
  int *q = (int *)realloc(p, 2 * sizeof(int));
  int r = *p;
  free(q);
  return r;
}
