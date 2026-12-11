// expect: rejected cerastes-ghost @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15: `++g` of a ghost local (a ghost statement is an assignment `x = e`, a declaration or a lemma call; nothing else)
// Pre-registered from record 0074 (Part G), before any run: one rejection at the marked line, tag `ghost` (UNSURE: `annotation_side_effect` if the annotation reader scans the expression first); the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  CERASTES_GHOST(int g = 0);
  CERASTES_GHOST(++g);  // <- here
  return x;
}
