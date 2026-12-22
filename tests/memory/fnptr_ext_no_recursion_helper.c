// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (answer 715), item 7: the implementer does not reach a function that calls the function without a body
#include <cerastes.h>
#include <stddef.h>

void hook(void (*cb)(int))
    CERASTES_ENSURES(true);

static void helper(void)
{
  hook(NULL);
}

static void cb(int x)
{
  (void)x;
}

void start(void)
{
  helper();
  hook(cb);
}
