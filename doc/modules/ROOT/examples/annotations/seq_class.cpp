// expect: verified
// expect: native-ok
// mode: c++20
// The class cerastes::seq<int> beside the C spelling cerastes_seq(int): the same sequences, the same rows. The members empty, front, subseq(i), first(n), + and == in contracts, and the conversions between the two spellings.
// Derived from tests/annotations/seq_sum_class.cpp, seq_take_drop_cat_class.cpp and seq_class_mixed_spelling.cpp.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE long long seq_sum(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000000)
    CERASTES_ENSURES(r, -2147483648LL * (long long)s.size() <= r && r <= 2147483647LL * (long long)s.size())
    CERASTES_DECREASES(s.size())
{
  return s.empty() ? 0 : s.front() + seq_sum(s.subseq(1));
}

CERASTES_PURE bool split_joins(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= s.size())
    CERASTES_ENSURES(r, r)
{
  return s.first(n) + s.subseq(n) == s;
}

CERASTES_PURE long long sum_of_c(cerastes_seq(int) c)
    CERASTES_REQUIRES(cerastes_seq_len(c) < 1000000)
{
  return seq_sum(c);
}

CERASTES_PURE bool same_length(cerastes::seq<int> s)
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_len(s.c_seq()) == s.size();
}
// end::source[]
