// expect: verified
// expect: native-ok
// run-contracts: ok
// `cerastes_old` under `!` and `&&`, and in a comparison under `==`: an unknown that counts as true would make these false, but the
// clause is not reported once it was reached.
#include <cerastes.h>

// an unknown handed to a `bool` parameter is true, with the mark set
CERASTES_PURE bool negated(const bool b)
{
    return !b;
}

void leave(const bool* const flag)
    CERASTES_REQUIRES(cerastes_reads(*flag))
    CERASTES_ENSURES(cerastes_reads(*flag) && negated(cerastes_old(*flag)) == !*flag)
{
    (void)flag;
}

// an unknown under `!` and `&&`
int not_positive(int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
    CERASTES_ENSURES(r, !(cerastes_old(*p) > 0 && r == 1))
    CERASTES_ENSURES(r, cerastes_old(*p) > 0 ? r == 0 : r == 1)
    CERASTES_ENSURES(*p == cerastes_old(*p))
{
    return *p > 0 ? 0 : 1;
}

// an unknown in a comparison under `==`
bool unchanged(int* const p, const bool wanted)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0)
    CERASTES_ENSURES(r, r == (wanted && *p == cerastes_old(*p)))
{
    if (*p != 0) {
        *p = 0;
        return false;
    }
    return wanted;
}

int main()
{
    int c = -3;
    const int below = not_positive(&c);
    int d = 4;
    const int above = not_positive(&d);
    int e = 9;
    const bool changed = unchanged(&e, true);
    int f = 0;
    const bool same = unchanged(&f, true);
    const bool flag = false;
    leave(&flag);
    CERASTES_CHECK(below == 1 && above == 0 && !changed && same);
    return below == 1 && above == 0 && !changed && same ? 0 : 1;
}
