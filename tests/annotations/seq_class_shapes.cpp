// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (e) (Audit X should-fix 3 (c)): shapes the reader accepts: a default argument of the class type of a `pure` function (`S s = S(1, 2, 3)`), the operator-function syntax (`s.operator==(s)`, `s.operator[](0)`, `s.operator+(t)`), an explicit template argument (`s.first<unsigned char>(3)`), and the qualified member name `s.S::size()`
// Pre-registered from record 0074 (Part X, Audit X should-fix), before any run: verifies (twins: negative/seq_class_shapes_default_argument.cpp, seq_class_shapes_operator_wrong.cpp, seq_class_shapes_template_argument.cpp, seq_class_shapes_qualified_wrong.cpp)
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
  CERASTES_CHECK(has_three());
  CERASTES_CHECK(!has_three(S(1)));
}
