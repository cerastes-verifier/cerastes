// C23 6.7.4.1: a pointer to a qualified function type; cerastes means to refuse it (encode.cpp 42589), but the front end
// drops the qualifier first (#925). gcc reads the call as one that never returns.
#include <cerastes.h>
typedef void step_fn(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 1);
static void set(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 1)
{
  *p = 1;
}
static void run(volatile step_fn *f, int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && f != 0)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 1)
{
  f(p);
}
int main(void)
{
  int x = 0;
  run(set, &x);
  CERASTES_CHECK(x == 1);
  return x - 1;
}
