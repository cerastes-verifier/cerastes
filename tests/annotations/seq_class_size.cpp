// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 items 6 and 12 (`size()`): exact, with no length bound stated, as an operand of a comparison, as the measure of a recursion (`drain` through `first(0)`), as the count of `first`, as the index of `operator[]`
// Pre-registered from record 0074 (Part X), before any run: verifies (twins: negative/seq_class_size_measure_not_decreasing.cpp; the conversion row of `size()` elsewhere: seq_class_size_arith.cpp and its twins)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int drain(cerastes::seq<int> s)
    CERASTES_DECREASES(s.size())
{
  return s.size() == 0 ? 0 : drain(s.first(0));
}

CERASTES_PURE bool length_order(cerastes::seq<int> s, cerastes::seq<int> t, size_t n)
    CERASTES_REQUIRES(n <= s.size() && s.size() < t.size())
    CERASTES_ENSURES(r, r)
{
  return s.first(n).size() < t.size() && (s + t).size() >= t.size();
}

CERASTES_PURE bool size_as_count(cerastes::seq<int> a, cerastes::seq<int> b)
    CERASTES_REQUIRES(0 < b.size())
    CERASTES_ENSURES(r, r)
{
  return a.first(a.size()) == a && (a + b).first(a.size()) == a && (a + b)[a.size()] == b[0];
}

void use_drain(void)
{
  CERASTES_CHECK(drain(cerastes::seq<int>()) == 0);
  CERASTES_CHECK(drain(cerastes::seq<int>(1, 2, 3)) == 0);
}
