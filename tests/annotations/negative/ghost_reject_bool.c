// expect: rejected cerastes-ghost @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15 (home M8): a ghost local of type `bool` (`bool` is no ghost local type, item 15, and no sequence element type either, item 1)
// Pre-registered from record 0074 (Part G), before any run: one rejection `cerastes-ghost` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int f(int x)
{
  CERASTES_GHOST(bool b = true);  // <- here
  return x;
}
