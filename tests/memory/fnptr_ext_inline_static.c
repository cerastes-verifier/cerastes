// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `static inline` function that takes a callback and does not call it: nothing calls back, and there is no cycle
// Written for record 0076 item 8 (questions 835) before the code stood (test-mutator-c)
#include <cerastes.h>
#include <stddef.h>

typedef void cb_fn(void) CERASTES_ENSURES(1 == 1);

static inline void run(cb_fn* f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(1 == 1)
{
  (void)f;
}

static void again(void)
    CERASTES_ENSURES(1 == 1)
{
  run(again);
}

int main(void)
{
  int x = 1;
  again();
  CERASTES_CHECK(x == 1);
  return x - 1;
}
