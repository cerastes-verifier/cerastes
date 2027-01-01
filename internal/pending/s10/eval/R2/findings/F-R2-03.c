// H01: `p == (free(p), q)`: the comparison uses p's value after free(p), in every order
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
  int r = (p == (free(p), q));
  return r;
}
