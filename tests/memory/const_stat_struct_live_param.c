// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `&g.x` for a parameter that a contract names with `cerastes_live` only: the callee owns nothing of it, takes the liveness share and gives it back
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

static int watch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == 1)
{
  return p != NULL;
}

int holder(void)
    CERASTES_ENSURES(r, r == 1)
{
  return watch(&P.x);
}

int main(void)
{
  int b = holder();
  CERASTES_CHECK(b == 1);
  return b - 1;
}
