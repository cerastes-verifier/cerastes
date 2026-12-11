// expect: rejected cerastes-sequence @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 items 2 and 15: a sequence ghost local initialized from an integer (`s = 0`): every other conversion of a sequence is refused (`sequence`, the sequence reader owns the form)
// Pre-registered from record 0074 (Part G), before any run: one rejection `sequence` at the marked line (UNSURE: the front end may print `ghost` or an EDG conversion error first); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  CERASTES_GHOST(cerastes_seq(int) s = 0);  // <- here
  return x;
}
