#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int main(void)
{
  struct W w = {NULL, 0};
  struct W *h = &w;
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  (free(p), h)->p = p;
  return w.k;
}
