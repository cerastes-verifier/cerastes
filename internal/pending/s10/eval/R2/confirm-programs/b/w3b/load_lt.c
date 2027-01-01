#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  size_t n = 2;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int *q = p + 1;
  int *b[1] = {q};
  int r = (p < b[(free(p), 0)]);
  return r - 1;
}
