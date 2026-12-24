// expect: verified
// expect: native-ok
// run-contracts: ok
// Ghost sequences stand as the empty sequence at run time, in the C and the C++ spelling: each clause here is true of the real
// sequences and would be false of the empty one, and the recursive pure functions written `len > 0 ? ... : base` end.
#include <cerastes.h>

// no arithmetic and no `ensures`: a `const` C sequence parameter draws `-Wignored-qualifiers` without the opt-in
CERASTES_PURE bool positive(cerastes_seq(int) s)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
    return cerastes_seq_len(s) > 0 ? cerastes_seq_at(s, 0) > 0 && positive(cerastes_seq_drop(s, 1)) : true;
}

CERASTES_PURE long long total_cpp(const cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000000)
    CERASTES_ENSURES(r, -2147483648LL * (long long)s.size() <= r && r <= 2147483647LL * (long long)s.size())
    CERASTES_DECREASES(s.size())
{
    return s.size() > 0 ? s.front() + total_cpp(s.subseq(1)) : 0;
}

int main()
{
    CERASTES_CHECK(cerastes_seq_len(cerastes_seq_of(int, 1, 2)) == 2);
    CERASTES_CHECK(cerastes_seq_at(cerastes_seq_concat(cerastes_seq_of(int, 1), cerastes_seq_of(int, 2)), 1) == 2);
    CERASTES_CHECK(cerastes_seq_len(cerastes_seq_take(cerastes_seq_of(int, 1, 2, 3), 2)) == 2);
    CERASTES_CHECK(cerastes_seq_len(cerastes_seq_drop(cerastes_seq_of(int, 1, 2, 3), 2)) == 1);
    CERASTES_CHECK(cerastes_seq_len(cerastes_seq_empty(int)) == 0 && positive(cerastes_seq_empty(int)));
    CERASTES_CHECK(positive(cerastes_seq_of(int, 1)));

    CERASTES_CHECK(cerastes::seq<int>(1, 2).size() == 2);
    CERASTES_CHECK(cerastes::seq<int>(1, 2)[1] == 2);
    CERASTES_CHECK(cerastes::seq<int>(4, 5).front() == 4 && cerastes::seq<int>(4, 5).back() == 5);
    CERASTES_CHECK(!cerastes::seq<int>(1).empty());
    CERASTES_CHECK(cerastes::seq<int>(1) + cerastes::seq<int>(2) == cerastes::seq<int>(1, 2));
    CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).first(2).size() == 2 && cerastes::seq<int>(1, 2, 3).last(1).size() == 1);
    CERASTES_CHECK(cerastes::seq<int>(1, 2, 3).subseq(1, 2).size() == 1);
    CERASTES_CHECK(total_cpp(cerastes::seq<int>(1, 2)) <= 4294967294LL);
    return 0;
}
