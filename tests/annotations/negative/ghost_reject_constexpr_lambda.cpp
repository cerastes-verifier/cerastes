// expect: rejected spec_only_in_constexpr @ L14
// expect: rejected spec_only_in_constexpr @ L20
// expect: rejected spec_only_in_constexpr @ L27
// expect: native-ok
// mode: c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: 0074 item 14 (x) and 18 (C++): ghost code in a `constexpr` function, a `consteval` function and a lambda (the fork refuses all three: EDG's error `spec_only_in_constexpr`)
// Pre-registered from record 0074 (Part G), before any run: three EDG errors `spec_only_in_constexpr`, one per marked line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

constexpr int f(int x)
{
  CERASTES_GHOST(int a = x);  // <- here
  return x;
}

consteval int h(int x)
{
  CERASTES_GHOST(int b = x);  // <- here2
  return x;
}

int l(int x)
{
  auto lam = [](int v) {
    CERASTES_GHOST(int c = v);  // <- here3
    return v;
  };
  return lam(x);
}
