// a pure function over a non-empty sequence: its base case is length 1
#include <cerastes.h>
CERASTES_PURE int least(cerastes_seq(int) const s)
    CERASTES_REQUIRES(cerastes_seq_len(s) >= 1)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
    return cerastes_seq_len(s) == 1 ? cerastes_seq_at(s, 0) : least(cerastes_seq_drop(s, 1));
}
int five(const int x)
    CERASTES_ENSURES(r, r == least(cerastes_seq_of(int, 5)))
{
    (void)x;
    return 5;
}
int main()
{
    CERASTES_CHECK(least(cerastes_seq_of(int, 5)) == 5);
    return five(1) - 5;
}
