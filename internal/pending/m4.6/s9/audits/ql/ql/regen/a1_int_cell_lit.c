#include <cerastes.h>
#include <stddef.h>
void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p)) { *p = 1; }
void f(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p))
{
  const char *s = "abc";
  char c = s[0];
  (void)c;
  set(p);
}
