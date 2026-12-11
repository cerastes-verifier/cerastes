// expect: error check @ L13
// mode: c23, c++20
// twin: tests/annotations/ghost_int_chain.c
// Pins: 0074 items 13 (b) and 15: a RAW ghost assignment `[[cerastes::ghost(g = g + 1)]];` after a raw ghost declaration is read and encoded as the macro's: `g` is 2 after it, and the `check` of `g == 3` fails at its line (no native-ok: raw attribute)
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int raw_two(int x)
{
  [[cerastes::ghost(int g = 1)]];
  [[cerastes::ghost(g = g + 1)]];
  CERASTES_CHECK(g == 3);  // <- here
  return x;
}
