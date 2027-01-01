// H01b: an aggregate's pointer leaf beside a later leaf that frees it (a compound literal's list: C)
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  struct W w = (struct W){p, (free(p), 0)};
  return w.k;
}
