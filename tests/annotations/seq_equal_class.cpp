// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the twin proof of seq_equal.c, line for line): `==`, `!=` and `+` of the class: reflexive, symmetric, extensional (associativity of `+`), and distinct sequences differ
// Pre-registered from record 0074 (Part X), before any run: verifies, as the C original (twins: negative/seq_class_eq_wrong.cpp, negative/seq_class_neq_wrong.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool equality_facts(cerastes::seq<int> a, cerastes::seq<int> b, cerastes::seq<int> c)
    CERASTES_ENSURES(r, r)
{
  return a == a + cerastes::seq<int>() && (!(a == b) || b == a) && (a + b) + c == a + (b + c);
}

void inequality_concrete(void)
{
  CERASTES_CHECK(cerastes::seq<int>(1) != cerastes::seq<int>(2));
  CERASTES_CHECK(cerastes::seq<int>(1, 2) == cerastes::seq<int>(1) + cerastes::seq<int>(2));
  CERASTES_CHECK(cerastes::seq<int>(1, 2) != cerastes::seq<int>(2, 1));
}
