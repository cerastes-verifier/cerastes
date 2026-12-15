// expect: error conversion @ L15
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_shapes.cpp
// Pins: 0074 item 12 (e) (Audit X should-fix 3 (c)): an explicit template argument keeps its conversion row: the count `n == 300` does not fit `unsigned char`
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `conversion` at the return line (audit-x/p/m_move.cpp `mv22`)
#include <cerastes.h>
#include <stddef.h>

using S = cerastes::seq<int>;

CERASTES_PURE S first_many(S s, int n)
    CERASTES_REQUIRES(s.size() == 300 && n == 300)
{
  return s.first<unsigned char>(n);  // <- here
}
