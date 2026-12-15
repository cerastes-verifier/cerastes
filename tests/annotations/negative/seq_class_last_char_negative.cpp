// expect: error conversion @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_count_types.cpp
// Pins: 0074 item 12 (b) and (d): `last(n)` with a `signed char` count (`signed` so that the claim does not rest on the signedness of plain `char`) that may be negative: the `conversion` row of the count
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `conversion` at the return line (audit-x/p/rows1.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> last_char_negative(cerastes::seq<int> s, signed char n)
    CERASTES_REQUIRES(s.size() == 2 && n <= 2)
{
  return s.last(n);  // <- here
}
