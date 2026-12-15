// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_integer_types.cpp
// Pins: 0074 item 12 (b): an `unsigned long long` index with `c <= s.size()` (one past the end allowed): the row `i < size()` of `operator[]` fails, as for `size_t`
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int by_unsigned_long_long(cerastes::seq<int> s, unsigned long long c)
    CERASTES_REQUIRES(c <= s.size())
{
  return s[c];  // <- here
}
