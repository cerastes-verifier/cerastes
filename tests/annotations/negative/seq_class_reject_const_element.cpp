// expect: rejected cerastes-sequence @ L11
// expect: rejected cerastes-sequence @ L18
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_empty.cpp
// Pins: 0074 item 12 (c) (home M8; a qualified element is refused, unlike `cerastes_seq(const int)`, which item 1 reads as `cerastes_seq(int)`; no consumer): `cerastes::seq<const int>` as a `pure` function's parameter and as its result
// Pre-registered from record 0074 (Part X), before any run: two rejections `sequence`, one per declaration
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int const_parameter(cerastes::seq<const int> s, int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  (void)s;
  return k;
}

CERASTES_PURE cerastes::seq<const int> const_result(int k)  // <- here
    CERASTES_REQUIRES(0 <= k)
{
  (void)k;
  return cerastes::seq<const int>();
}
