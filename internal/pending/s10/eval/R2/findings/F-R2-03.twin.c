// H01 twin: the same use after the free, in two statements: `lifetime`
#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  int x = 0;
  int *q = &x;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  free(p);
  int r = (p == q);
  return r;
}
