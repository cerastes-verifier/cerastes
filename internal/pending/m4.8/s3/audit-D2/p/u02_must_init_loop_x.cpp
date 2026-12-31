#include <cerastes.h>
#include <stdlib.h>
#include <string.h>
void f(int *p CERASTES_MUST_INIT, int n) CERASTES_REQUIRES(1 <= n && n <= 9 && cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (i == 0 || *p == i))
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; *p = i; }
}
void g(int *p CERASTES_MUST_INIT, int n) CERASTES_REQUIRES(1 <= n && n <= 9 && cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; *p = i; }
}
