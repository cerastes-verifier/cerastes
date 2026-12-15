// expect: error conversion @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_front_back.cpp
// Pins: 0074 item 12 (d): `back()` with `1 <= size()` stated and no upper bound on the length: the length under a subtraction gets item 6's `conversion` row, which is not provable (a bound the program does not state is a false alarm; P92b's back_b.c)
// Pre-registered from record 0074 (Part X), before any run: one error, `conversion` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int tail_element(cerastes::seq<int> s)
    CERASTES_REQUIRES(1 <= s.size())
{
  return s.back();  // <- here
}
