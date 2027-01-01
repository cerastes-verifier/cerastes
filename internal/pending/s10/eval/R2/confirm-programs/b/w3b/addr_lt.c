#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  size_t n = 2;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int r = (p < &p[(free(p), 1)]);
  return r - 1;
}
