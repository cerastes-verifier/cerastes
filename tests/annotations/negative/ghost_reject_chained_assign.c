// expect: rejected cerastes-ghost @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15: a chained assignment `g = h = 1` of two ghost locals
// Pre-registered from record 0074 (Part G), before any run: one rejection at the marked line, tag `ghost` (UNSURE: `annotation_side_effect`); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  CERASTES_GHOST(int g = 0);
  CERASTES_GHOST(int h = 0);
  CERASTES_GHOST(g = h = 1);  // <- here
  return x;
}
