// proposed pins for the empty sequence: recursions that end only if len is 0, empty() and == true
#include <cerastes.h>
CERASTES_PURE int c_len(cerastes_seq(int) s) CERASTES_DECREASES(cerastes_seq_len(s))
{ return cerastes_seq_len(s) > 0 ? c_len(cerastes_seq_drop(s, 1)) : 0; }
CERASTES_PURE int cpp_empty(const cerastes::seq<int> s) CERASTES_DECREASES(s.size())
{ return s.empty() ? 0 : cpp_empty(s.subseq(1)); }
CERASTES_PURE int cpp_eq(const cerastes::seq<int> s) CERASTES_DECREASES(s.size())
{ return s == cerastes::seq<int>() ? 0 : cpp_eq(s.subseq(1)); }
int main()
{
    int x = 0;
    CERASTES_CHECK(c_len(cerastes_seq_empty(int)) == 0);
    CERASTES_CHECK(cpp_empty(cerastes::seq<int>()) == 0);
    CERASTES_CHECK(cpp_eq(cerastes::seq<int>()) == 0);
    return x;
}
