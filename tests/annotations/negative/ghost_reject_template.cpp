// expect: rejected spec_only_in_template @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 14 (v) (C++): a ghost local inside a template (EDG's error `spec_only_in_template`)
// Pre-registered from record 0074 (Part G), before any run: one rejection `spec_only_in_template` at the marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

template <typename T>
T f(T x)
{
  CERASTES_GHOST(int g = 0);  // <- here
  return x;
}

int use(int x)
{
  return f(x);
}
