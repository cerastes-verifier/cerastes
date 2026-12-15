// expect: error postcondition @ L16
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_shapes.cpp
// Pins: 0074 item 12 (e): `s.operator+(t)` is `s + t`, and `+` is not commutative: the claim `s.operator+(t) == t + s` fails
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `postcondition` at the return line
#include <cerastes.h>
#include <stddef.h>

using S = cerastes::seq<int>;

CERASTES_PURE bool operator_syntax(S s, S t)
    CERASTES_REQUIRES(1 <= s.size() && 1 <= t.size() && s[0] != t[0])
    CERASTES_ENSURES(r, r)
{
  return s.operator+(t) == t + s;  // <- here
}
