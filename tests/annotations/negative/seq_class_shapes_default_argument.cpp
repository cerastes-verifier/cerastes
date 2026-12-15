// expect: error check @ L40
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_shapes.cpp
// Pins: 0074 item 12 (e): the default argument is read as written: `has_three()` is true, and the `check` that claims the opposite fails (audit-x/p/u_default.cpp `b1`)
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: one error, `check` at the marked line
#include <cerastes.h>
#include <stddef.h>

using S = cerastes::seq<int>;

CERASTES_PURE bool has_three(S s = S(1, 2, 3))
    CERASTES_ENSURES(r, r == (s.size() == 3))
{
  return s.size() == 3;
}

CERASTES_PURE bool operator_syntax(S s, S t)
    CERASTES_REQUIRES(1 <= s.size())
    CERASTES_ENSURES(r, r)
{
  return s.operator==(s) && s.operator[](0) == s[0] && s.operator+(t) == s + t;
}

CERASTES_PURE S first_three(S s)
    CERASTES_REQUIRES(3 <= s.size())
    CERASTES_ENSURES(r, r.size() == 3)
{
  return s.first<unsigned char>(3);
}

CERASTES_PURE bool qualified_name(S s)
    CERASTES_ENSURES(r, r)
{
  return s.S::size() == s.size();
}

void use_default(void)
{
  CERASTES_CHECK(!has_three());  // <- here
  CERASTES_CHECK(!has_three(S(1)));
}
