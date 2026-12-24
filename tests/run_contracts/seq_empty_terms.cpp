// expect: verified
// expect: native-ok
// run-contracts: ok
// A ghost sequence stands as the empty sequence (record 0008, "Amended by S17", item 4): its length is 0, `empty()` and `==`
// are true, in both spellings.  Each of these pure functions ends only so.
#include <cerastes.h>

CERASTES_PURE int c_len(cerastes_seq(int) s)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
    return cerastes_seq_len(s) > 0 ? c_len(cerastes_seq_drop(s, 1)) : 0;
}

CERASTES_PURE int cpp_size(const cerastes::seq<int> s)
    CERASTES_DECREASES(s.size())
{
    return s.size() > 0 ? cpp_size(s.subseq(1)) : 0;
}

CERASTES_PURE int cpp_empty(const cerastes::seq<int> s)
    CERASTES_DECREASES(s.size())
{
    return s.empty() ? 0 : cpp_empty(s.subseq(1));
}

CERASTES_PURE int cpp_equal(const cerastes::seq<int> s)
    CERASTES_DECREASES(s.size())
{
    return s == cerastes::seq<int>() ? 0 : cpp_equal(s.subseq(1));
}

int main()
{
    CERASTES_CHECK(c_len(cerastes_seq_empty(int)) == 0);
    CERASTES_CHECK(cpp_size(cerastes::seq<int>()) == 0);
    CERASTES_CHECK(cpp_empty(cerastes::seq<int>()) == 0);
    CERASTES_CHECK(cpp_equal(cerastes::seq<int>()) == 0);
    return 0;
}
