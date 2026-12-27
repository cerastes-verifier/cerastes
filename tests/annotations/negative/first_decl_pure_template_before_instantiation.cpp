// expect: rejected attr_must_also_appear_in_first_declaration @ L9
// expect: native-ok
// mode: c++20
// twin: tests/annotations/spec_functions/first_declaration_marks.c
// Pins: record 0007, amendment of 2026-12-26: a mark between a template's definition and its first instantiation is an error at the mark in cerastes's configuration
#include <cerastes.h>

template <class T> inline int one(T) { return 1; }
template <class T> CERASTES_PURE int one(T);  // <- here

int use(void)
{
  return one(0);
}
