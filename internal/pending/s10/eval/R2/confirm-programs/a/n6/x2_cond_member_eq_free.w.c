#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct S { int x; int y; };
int main(void)
{
  int d = 1;
  struct S *s = (struct S *)malloc(sizeof(struct S));
  if (s == NULL) {
    return 0;
  }
  int *q = &d;
  int r = ((d == 1 ? &s->y : (int *)NULL) == (free(s), q));
  return r;
}
