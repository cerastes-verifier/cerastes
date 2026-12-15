// expect: error precondition @ L19
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_mixed_spelling.cpp
// Pins: 0074 item 12 (both spellings): `c_head(s.c_seq())` where `s` may be empty: the C function's `requires` row at the call, proved for the class value as for a C one (the callee's row is the same)
// Pre-registered from record 0074 (Part X), before any run: one error, `precondition` at the call line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int c_head(cerastes_seq(int) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
{
  return cerastes_seq_at(s, 0);
}

CERASTES_PURE int cpp_to_c(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000)
{
  return c_head(s.c_seq());  // <- here
}
