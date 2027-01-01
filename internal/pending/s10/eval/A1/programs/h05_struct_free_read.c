// H05: as h05_struct_free_unseq, and the callee reads *w.p: a use after free where the arguments are evaluated right to left
#include <cerastes.h>
#include <stdlib.h>
struct W { int *p; int k; };
int two(struct W w, int z)
    CERASTES_REQUIRES(cerastes_reads(*w.p))
    CERASTES_ENSURES(r, cerastes_reads(*w.p))
{
  return *w.p > 0 ? z : 0;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  *p = 1;
  struct W w = {p, 0};
  int r = two(w, (free(p), 0));
  return r;
}
