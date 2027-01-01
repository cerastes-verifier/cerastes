// H02 twin: without the second summand the exact sets are a chain: `lifetime` expected
#include <cerastes.h>
#include <stdlib.h>
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  int *e = p + 1;
  int r = ((free(p), p) < e);
  return r - 1;
}
