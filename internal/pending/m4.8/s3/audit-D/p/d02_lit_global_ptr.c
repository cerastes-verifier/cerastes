#include <cerastes.h>
#include <stddef.h>
static int *gp;
int len(const char *s) CERASTES_REQUIRES(cerastes_string(s)) CERASTES_ENSURES(r, cerastes_string(s) && r >= 0);
void set(int *p) CERASTES_REQUIRES(cerastes_owns(*p)) CERASTES_ENSURES(cerastes_owns(*p) && *p == 1) { *p = 1; }
int f(void) CERASTES_REQUIRES(cerastes_owns(gp) && gp != NULL && cerastes_owns(*gp)) CERASTES_ENSURES(r, cerastes_owns(gp) && gp == cerastes_old(gp) && cerastes_owns(*gp) && *gp == 1)
{
  int c = len("ab");
  set(gp);
  return c;
}
