// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/memory/lit_subscript_var.c
// Pins: requires i < 14 lets i name the terminator (value 0): ensures r > 0 fails (S61 (b) s61_b_index_loose_fail)
// Pre-registered from record 0075 items 8 and 10 (Part C1), before any run: postcondition at the marked line
#include <cerastes.h>
#include <stddef.h>
int h(size_t i)
    CERASTES_REQUIRES(i < 14)
    CERASTES_ENSURES(r, r > 0)
{
  return "Hello, world!"[i];  // <- here
}
