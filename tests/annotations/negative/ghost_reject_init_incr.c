// expect: rejected cerastes-annotation_side_effect @ L14
// expect: rejected cerastes-annotation_side_effect @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15: `x++` and `--x` in ghost initializers (a ghost expression has no side effect)
// Pre-registered from record 0074 (Part G), before any run: two rejections `annotation_side_effect`, one per marked line (UNSURE: the declaration's initializer may be read as `ghost`); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
    CERASTES_REQUIRES(0 < x && x < 100)
{
  CERASTES_GHOST(int g = x++);  // <- here
  CERASTES_GHOST(int h = --x);  // <- here2
  return x;
}
