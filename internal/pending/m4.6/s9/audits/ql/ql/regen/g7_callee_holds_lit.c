#include <cerastes.h>
#include <stddef.h>
int get(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { char c = "abc"[1]; *p = c; return c; }
int f(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p))
{
  char c = "abc"[0];
  return c + get(p) - 97 - 98;
}
