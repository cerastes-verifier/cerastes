// expect: verified
// expect: native-ok
// mode: c++20
// Pins: 0074 item 12 (the twin proof of seq_sum.c, line for line): `cerastes::seq<int>`, `size()`, `s[0]`, `subseq(1)` (the class's `cerastes_seq_drop(s, 1)`), `+` and the element constructor, as the C spelling's `seq_sum`: a recursive function, measure `s.size()`, the `long long` bounds
// Pre-registered from record 0074 (Part X), before any run: verifies, as the C original (twin: negative/seq_class_sum_wrong_bound.cpp, the class counterpart of negative/seq_sum_wrong_bound.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE long long seq_sum(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000000)
    CERASTES_ENSURES(r, -2147483648LL * (long long)s.size() <= r && r <= 2147483647LL * (long long)s.size())
    CERASTES_DECREASES(s.size())
{
  return s.size() == 0 ? 0 : s[0] + seq_sum(s.subseq(1));
}

CERASTES_PURE long long sum_both(cerastes::seq<int> a, cerastes::seq<int> b)
    CERASTES_REQUIRES(a.size() < 1000 && b.size() < 1000)
{
  return seq_sum(a + b);
}

void sum_checks(void)
{
  CERASTES_CHECK(seq_sum(cerastes::seq<int>()) == 0);
  CERASTES_CHECK(-4294967296LL <= seq_sum(cerastes::seq<int>(1, 2)) && seq_sum(cerastes::seq<int>(1, 2)) <= 4294967294LL);
}
