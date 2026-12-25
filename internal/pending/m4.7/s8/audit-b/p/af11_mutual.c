#include <cerastes.h>
#include <stddef.h>
int* get(void) CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));
void give(int* p) CERASTES_REQUIRES(cerastes_live(p)) CERASTES_ENSURES(cerastes_live(p));

static void b(int* p, int n);
static void a(int* p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_live(p))
    CERASTES_DECREASES(n)
{
  if (n > 0)
  {
    b(p, n - 1);
  }
}
static void b(int* p, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_live(p))
    CERASTES_DECREASES(n)
{
  if (n > 0)
  {
    a(p, n - 1);
  }
  else
  {
    give(p);
  }
}
void where(void)
{
  static int s;
  int* g = get();
  s = 3;
  *g = 5;
  CERASTES_CHECK(s == 3);
  a(&s, 3);
}
