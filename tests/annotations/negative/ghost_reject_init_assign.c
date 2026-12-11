// expect: rejected cerastes-annotation_side_effect @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15: an assignment in a ghost initializer (`int g = (y = 1)`)
// Pre-registered from record 0074 (Part G), before any run: one rejection `cerastes-annotation_side_effect` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  int y = 0;
  CERASTES_GHOST(int g = (y = 1));  // <- here
  return x + y;
}
