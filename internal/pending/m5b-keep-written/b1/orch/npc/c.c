#include <cerastes.h>
int f(int c)
    CERASTES_REQUIRES(c == 0)
    CERASTES_ENSURES(r, r == 7)
{
  int a[2] = {5, 7};
  int *p = a;
  return *((c ? (void *)(0 && c) : p) + 1);
}
int main(void) { return f(0); }
