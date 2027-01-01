// H01c: `p != (free(p), (int *)NULL)` and the stored form inside an expression
#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int r = (p != (free(p), (int *)NULL));
  return r - 1;
}
