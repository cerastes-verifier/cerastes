// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two halves that fit: a body that is lent a global by `owns(g)` may give it back as `owns(*r)`
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct k {
  const int v;
};

static struct k g = {1};

struct k *pick(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  return &g;
}

int main(void)
{
  struct k *q = pick();
  (void)q;
  return 0;  // end
}
