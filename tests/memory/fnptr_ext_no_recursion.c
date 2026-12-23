// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (answer 715), item 7: a function passes another one to a function without a body; no cycle
#include <cerastes.h>
#include <stddef.h>

void hook(void (*cb)(int))
    CERASTES_ENSURES(true);

static void once(int x)
{
  (void)x;
}

void again(int x)
{
  (void)x;
  hook(once);
}
