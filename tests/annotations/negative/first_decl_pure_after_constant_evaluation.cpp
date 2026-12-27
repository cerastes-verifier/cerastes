// expect: rejected attr_must_also_appear_in_first_declaration @ L10
// expect: native-ok
// mode: c++20
// twin: tests/annotations/spec_functions/first_declaration_marks.c
// Pins: record 0007, amendment of 2026-12-26: the reason for the rule: `one` was evaluated at compile time before the mark that forbids it, so the mark is refused
#include <cerastes.h>

constexpr int one() { return 1; }
static_assert(one() == 1);
CERASTES_PURE constexpr int one();  // <- here

int use(void)
{
  return one();
}
