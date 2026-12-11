// expect: rejected cerastes-ghost @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15 (home M8): a ghost local of a structure type
// Pre-registered from record 0074 (Part G), before any run: one rejection `cerastes-ghost` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

struct pt {
  int a;
  int b;
};

int f(int x)
{
  CERASTES_GHOST(struct pt p = {0, 0});  // <- here
  return x;
}
