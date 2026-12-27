// expect: rejected attr_must_also_appear_in_first_declaration @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/spec_functions/first_declaration_marks.c
// Pins: record 0007, amendment of 2026-12-26: a member function marked first on its definition outside the class is an error at the mark
#include <cerastes.h>

struct S {
  int n;
  int get() const;
};
CERASTES_PURE int S::get() const  // <- here
{
  return 1;
}
