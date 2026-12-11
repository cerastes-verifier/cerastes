// expect: rejected cerastes-call_in_annotation @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 15 (an initializer is an annotation expression): a call of a real function in a ghost initializer (`call_in_annotation`, record 0011 item 7)
// Pre-registered from record 0074 (Part G), before any run: one rejection `cerastes-call_in_annotation` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

int real(int v)
{
  return v;
}

int f(int x)
{
  CERASTES_GHOST(int g = real(x));  // <- here
  return x;
}
