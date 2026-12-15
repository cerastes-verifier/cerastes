// expect: error conversion @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_count_types.cpp
// Pins: 0074 item 12 (b) and (d) (Audit X should-fix 3 (a)): `last(n)` with an `int` count that may be negative: the count's conversion to `size_t` fails its `conversion` row (its upper bound holds)
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `conversion` at the return line (audit-x/p/rows1.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> last_int_negative(cerastes::seq<int> s, int n)
    CERASTES_REQUIRES(s.size() == 2 && n <= 2)
{
  return s.last(n);  // <- here
}
