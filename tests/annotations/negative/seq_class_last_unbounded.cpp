// expect: error conversion @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_first_last.cpp
// Pins: 0074 item 12 (d): `last(n)` with `n <= size()` stated and no upper bound on the length: the length under a subtraction gets item 6's `conversion` row (P92b's last_b.c)
// Pre-registered from record 0074 (Part X), before any run: one error, `conversion` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> last_n(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= s.size())
{
  return s.last(n);  // <- here
}
