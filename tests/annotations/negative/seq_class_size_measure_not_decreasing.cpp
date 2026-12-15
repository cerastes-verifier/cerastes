// expect: error termination @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_size.cpp
// Pins: 0074 items 6 and 12: the measure `s.size()` does not decrease: the call passes `s.first(s.size())`, the whole sequence
// Pre-registered from record 0074 (Part X), before any run: one error, `termination` at the return line (the C spelling's seq_measure_not_decreasing.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int stuck(cerastes::seq<int> s)
    CERASTES_DECREASES(s.size())
{
  return s.size() == 0 ? 0 : stuck(s.first(s.size()));  // <- here
}

void use_stuck(void)
{
  CERASTES_CHECK(stuck(cerastes::seq<int>()) == 0);
}
