// expect: error conversion @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_count_types.cpp
// Pins: 0074 item 12 (b) and (d): `subseq(i, j)` of an `unsigned` and an `int` whose `j` may be negative: the `conversion` row of the converted operand `j`
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `conversion` at the return line (audit-x/p/rows1.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> subseq_mixed_negative(cerastes::seq<int> s, unsigned i, int j)
    CERASTES_REQUIRES(s.size() == 3 && i == 0 && j <= 3)
{
  return s.subseq(i, j);  // <- here
}
