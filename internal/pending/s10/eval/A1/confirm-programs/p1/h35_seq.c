#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W h = {p, 0};
  free(p);
  struct W w = h;
  return w.k;
}
