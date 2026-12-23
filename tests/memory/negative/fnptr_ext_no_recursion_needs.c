// expect: error function-type:precondition @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_no_recursion.c
// Pins: record 0076 item 8 (answer 715): the function passed on needs more than the type gives
#include <cerastes.h>
#include <stddef.h>

void hook(void (*cb)(int))
    CERASTES_ENSURES(true);

static void once(int x)
    CERASTES_REQUIRES(x > 0)
{
  (void)x;
}

void again(int x)
{
  (void)x;
  hook(once);  // <- here
}
