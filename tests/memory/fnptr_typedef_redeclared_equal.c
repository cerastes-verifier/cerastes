// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 12, the amendment of 2026-12-26 (question 744, rule 4): a typedef declared again with contracts that say the same in other names is accepted, and the contract is the one read through it (a call through `handler` gives `step_fn`'s ensures)
// Pre-registered from record 0076 (the amendment) before the code: verifies
#include <cerastes.h>
#include <stddef.h>

typedef int step_fn(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r == x);
typedef int step_fn(int y) CERASTES_REQUIRES(y > 0) CERASTES_ENSURES(q, q == y);
typedef step_fn *handler;
typedef step_fn *handler;

int use(handler h)
    CERASTES_REQUIRES(h != NULL)
    CERASTES_ENSURES(r, r == 5)
{
  return h(5);
}
