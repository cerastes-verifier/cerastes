// expect: error check @ L12
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 items 13 (b) and 15: the RAW attribute `[[cerastes::ghost(int g = 1)]];` (what `CERASTES_GHOST` expands to) is read and encoded as the macro is: the `check` of `g == 2` fails at its line (no native-ok: an unknown scoped attribute is a `-Werror` error to Apple clang and GCC; the owner of the plan, 2026-12-11: raw forms are covered by must-fail twins in negative/, no tests/ghost_raw/)
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int raw_one(int x)
{
  [[cerastes::ghost(int g = 1)]];
  CERASTES_CHECK(g == 2);  // <- here
  return x;
}
