// expect: rejected attr_must_also_appear_in_first_declaration @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/spec_functions/first_declaration_marks.c
// Pins: record 0007, amendment of 2026-12-26: `predicate` first on a later declaration is an error at the mark
#include <cerastes.h>

bool positive(int x);
CERASTES_PREDICATE bool positive(int x);  // <- here
bool positive(int x)
{
  return x > 0;
}
