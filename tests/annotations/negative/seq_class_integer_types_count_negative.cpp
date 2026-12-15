// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_integer_types.cpp
// Pins: 0074 item 12 (b): a `short` count of `first(n)` that may be negative (`n <= 2` only): the row `0 <= n` of `_take` fails
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `out-of-bounds` at the return line (audit-x/p/rows1.cpp `first_int_neg`, an `int` count, reports `out-of-bounds`)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> first_short(cerastes::seq<int> s, short n)
    CERASTES_REQUIRES(s.size() == 2 && n <= 2)
{
  return s.first(n);  // <- here
}
