#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int *q = NULL;
  int r = (p == (free(p), (q = (int *)malloc(sizeof(int)), q)));
  CERASTES_CHECK(r == 0);
  free(q);
  return r;
}
