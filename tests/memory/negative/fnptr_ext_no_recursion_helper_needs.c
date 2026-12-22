// expect: error function-type:precondition @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_no_recursion_helper.c
// Pins: record 0076 item 8 (answer 715): the implementer beside the helper needs more than the type gives
#include <cerastes.h>
#include <stddef.h>

void hook(void (*cb)(int))
    CERASTES_ENSURES(true);

static void helper(void)
{
  hook(NULL);
}

static void cb(int x)
    CERASTES_REQUIRES(x > 0)
{
  (void)x;
}

void start(void)
{
  helper();
  hook(cb);  // <- here
}
