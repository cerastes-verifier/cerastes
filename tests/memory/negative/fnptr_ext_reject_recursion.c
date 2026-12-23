// expect: rejected cerastes-function_pointer_recursion @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_ext_no_recursion.c
// Pins: record 0076 item 8 (answer 715), item 7: a function passes itself to a function without a body, which counts as calling through the type: refused
#include <cerastes.h>
#include <stddef.h>

void hook(void (*cb)(int))
    CERASTES_ENSURES(true);

void again(int x)
{
  (void)x;
  hook(again);  // <- here
}
