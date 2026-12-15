// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (`operator+` is `_concat`): the empty sequence is a unit, the first part of a sum is its left operand, the length of a sum bounds each part, a concrete sum
// Pre-registered from record 0074 (Part X), before any run: verifies (twin: negative/seq_class_concat_wrong.cpp)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool concat_facts(cerastes::seq<int> a, cerastes::seq<int> b)
    CERASTES_ENSURES(r, r)
{
  return (a + b).first(a.size()) == a && (a + b).size() >= a.size() && (a + b).size() >= b.size() && a + cerastes::seq<int>() == a && cerastes::seq<int>() + a == a;
}

void concat_concrete(void)
{
  CERASTES_CHECK(cerastes::seq<int>(1) + cerastes::seq<int>(2, 3) == cerastes::seq<int>(1, 2, 3));
  CERASTES_CHECK((cerastes::seq<int>(1) + cerastes::seq<int>(2, 3)).size() == 3);
}
