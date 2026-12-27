// expect: rejected attr_must_also_appear_in_first_declaration @ L9
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/spec_functions/first_declaration_marks.c
// Pins: record 0007, amendment of 2026-12-26: a `pure` definition after a plain declaration is an error at the mark
#include <cerastes.h>

int twice(int x);
CERASTES_PURE int twice(int x)  // <- here
{
  return x;
}
