// expect: error postcondition @ L16
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_shapes.cpp
// Pins: 0074 item 12 (e): `s.S::size()` is `size()`: for a sequence of three elements the claim that it is two fails
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `postcondition` at the return line
#include <cerastes.h>
#include <stddef.h>

using S = cerastes::seq<int>;

CERASTES_PURE bool qualified_name(S s)
    CERASTES_REQUIRES(s.size() == 3)
    CERASTES_ENSURES(r, r)
{
  return s.S::size() == 2;  // <- here
}
