// expect: rejected cerastes-function_pointer_recursion @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_no_recursion_helper.c
// Pins: record 0076 item 8 (answer 715), item 7: an implementer calls a function that calls the function without a body: the cycle closes through it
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
  helper();
}

void start(void)
{
  hook(cb);  // <- here
}
