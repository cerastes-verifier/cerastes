#include <cerastes.h>
int f(int c)
    CERASTES_REQUIRES(c == 0)
    CERASTES_ENSURES(r, r == 7)
{
  int a[2] = {5, 7};
  int *p = a;
  int *q = (int *)((c ? (void *)(int)(float)0 : p) + 1);
  return *q;
}
int main(void) { return f(0); }
