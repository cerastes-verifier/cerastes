// expect: rejected cerastes-call_in_annotation @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15: `malloc` in a ghost initializer (a call of an allocation function)
// Pre-registered from record 0074 (Part G), before any run: one rejection `cerastes-call_in_annotation` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stdlib.h>

int f(int x)
{
  CERASTES_GHOST(int g = malloc(4) != NULL);  // <- here
  return x;
}
