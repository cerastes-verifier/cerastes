// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 12, the amendment of 2026-12-26 (question 744): one typedef written in several spellings, among them over two contract types whose contracts are equivalent, is accepted, and a call through it is checked against that contract
// Pre-registered from record 0076 (the amendment) before the run: verifies
#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r == x);
typedef int stride_fn(int y) CERASTES_REQUIRES(y > 0) CERASTES_ENSURES(q, q == y);
typedef step_fn *handler;
typedef stride_fn *handler;
typedef step_fn(*handler);

static int same(int x)
    CERASTES_REQUIRES(x > 0)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int use(handler h)
    CERASTES_REQUIRES(h != NULL)
    CERASTES_ENSURES(r, r == 5)
{
  return h(5);
}

int both(void)
    CERASTES_ENSURES(r, r == 5)
{
  return use(same);
}
