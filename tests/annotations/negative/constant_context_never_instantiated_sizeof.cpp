// expect: frontend-error cerastes-spec_call_in_code @ L11
// expect: native-ok
// mode: c++20
// twin: tests/annotations/spec_functions/constexpr_spec_functions.cpp
// Mutation of the twin: a `sizeof` operand in a template that is never instantiated calls the marked function.
// Pins: 0006 item 10, Audit B (owed by the pin move 10): the back end's constant-context pass reads templates that are never instantiated, where the front end evaluates nothing
#include <cerastes.h>

CERASTES_PURE constexpr int one(int) { return 1; }

template <class T> int size_of(T) { return sizeof(one(0)); }  // <- here
