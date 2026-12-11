// expect: error overflow @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15: a ghost initializer is an annotation expression with its rows: `x + 1` with `x` unbounded overflows at the statement's line
// Pre-registered from record 0074 (Part G), before any run: one error, `overflow` at the initializer's line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int step(int x)
{
  CERASTES_GHOST(int next = x + 1);  // <- here
  return x;
}
