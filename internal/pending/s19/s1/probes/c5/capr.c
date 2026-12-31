#include <cerastes.h>
#include <stddef.h>
void g(int *a, int n, int *k)
    CERASTES_REQUIRES(cerastes_owns(*k) && n >= 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns(*k) && n >= 0 && cerastes_owns_range(a, n));
void f(int *a, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(a, n))
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  (void)"abc"[0];
  int k = 0;
  g(a, n, &k);
}
int main(void)
{
  return 0;
}
