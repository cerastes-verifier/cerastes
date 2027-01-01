#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  size_t n = 2;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int r = (p < &p[1]);
  free(p);
  return r - 1;
}
