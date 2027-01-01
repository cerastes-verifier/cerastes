#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  size_t n = 2;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  p[0] = 0;
  p[1] = 0;
  int *q = p + 1;
  int *t = NULL;
  int r = (p < (t = q, (free(p), t)));
  return r - 1;
}
