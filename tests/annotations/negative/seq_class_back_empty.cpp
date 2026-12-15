// expect: error overflow @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_front_back.cpp
// Pins: 0074 item 12 (d): `back()` of a sequence that may be empty, the length bounded above: the unsigned subtraction `size() - 1` fails its `overflow` row (the row `1 <= size()`), never `out-of-bounds` (P92b's back_d.c)
// Pre-registered from record 0074 (Part X), before any run: one error, `overflow` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int tail_element(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000000)
{
  return s.back();  // <- here
}
