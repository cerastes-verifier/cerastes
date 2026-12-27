// expect: rejected terse_static_assert @ L14
// expect: native-ok
// mode: c++20
// twin: tests/annotations/spec_functions/constexpr_spec_functions.cpp
// Mutation of the twin: overload resolution evaluates the marked function in the substitution of one candidate.
// Pins: record 0006 item 10, Audit B (owed by the pin move 10): a marked function cannot be evaluated at compile time, so in a template's substitution this is a failure and another overload is chosen: an assertion that holds for clang and g++ fails here. Fail closed; templates are refused by `verify` beside it
#include <cerastes.h>

CERASTES_PURE constexpr int one(int) { return 1; }

template <class T> constexpr int pick(T, int) requires (one(T{}) == 1) { return 1; }
template <class T> constexpr int pick(T, long) { return 2; }

static_assert(pick(0, 0) == 1);  // <- here
