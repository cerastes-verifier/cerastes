// The record's rule: the atom of n is carried. Fails: the check (n is unknown after the call).
// A possible target with a static local that calls through the pointer and then checks the local (advisor-read.md,
// finding 1). fnptr_ext_k stands for a pointer this unit did not convert; get_hook stands for reading it.
#include <cerastes.h>

int get_hook(void) CERASTES_REQUIRES(true);

static int n;

int fnptr_ext_k(int x, int fp)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, cerastes_owns(n) && x <= r && r <= 200);

int fnptr_call_k(int x, int fp)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(r, cerastes_owns(n) && x <= r && r <= 200)
{
  return fnptr_ext_k(x, fp);
}

int g(int x)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(cerastes_owns(n))
{
  int h = get_hook();
  n = x;
  if (x > 0 && h != 0) {
    fnptr_call_k(0, h);
    CERASTES_CHECK(n == x);
  }
  return 0;
}
