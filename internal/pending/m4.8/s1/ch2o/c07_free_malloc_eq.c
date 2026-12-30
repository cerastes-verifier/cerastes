// CH2O, p.30 (2.5.7), p.102: undefined: p is indeterminate after free
#include <cerastes.h>
#include <stdlib.h>

int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  free(p);
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return 0;
  }
  if (p == q) {
    *q = 10;
    *p = 14;
  }
  free(q);
  return 0;
}
