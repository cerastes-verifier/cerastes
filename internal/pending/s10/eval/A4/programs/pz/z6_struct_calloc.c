#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct S { int x; int y; };

int main(void)
{
  struct S *p = (struct S *)calloc(1, sizeof(int));
  if (p == NULL) {
    return 0;
  }
  p->y = 1;
  int r = p->y;
  free(p);
  return r == 1 ? 0 : 1;
}
