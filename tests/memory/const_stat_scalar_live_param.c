// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `&K` for a parameter that a contract names with `cerastes_live` only: the callee owns nothing of it, takes the liveness share and gives it back
// Added after the group-row mutants of Part G1 (record 0078 item 4)
#include <cerastes.h>
#include <stddef.h>

static const int K = 4;

static int watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == 1)
{
  return p != NULL;
}

int holder(void)
    CERASTES_ENSURES(r, r == 1)
{
  return watch(&K);
}

int main(void)
{
  int b = holder();
  CERASTES_CHECK(b == 1);
  (void)b;
  return 0;
}
