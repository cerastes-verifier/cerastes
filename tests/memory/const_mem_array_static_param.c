// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `const` array member of a global and of a by-value parameter's copy
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>

struct rec {
  const int tag[3];
  int n;
};

static struct rec g = {{1, 2, 3}, 0};

static int sum(struct rec s)
    CERASTES_REQUIRES(s.n == 0)
    CERASTES_ENSURES(r, r == s.n)
{
  return s.n;
}

int main(void)
{
  CERASTES_CHECK(g.tag[2] == 3);
  g.n = 4;
  struct rec l = {{1, 2, 3}, 0};
  int t = sum(l);
  CERASTES_CHECK(t == 0 && g.n == 4);
  if (t != 0 || g.n != 4) {
    return 1;
  }
  return 0;  // end
}
