// expect: verified
// expect: native-ok
// run-contracts: ok
// `cerastes_old` is an unknown at run time: each of these postconditions holds, and a clause that comes out false after it reached
// an unknown is not reported.  Both paths of each function are taken.
#include <cerastes.h>

void inc(int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p) && *p < 1000)
    CERASTES_ENSURES(cerastes_owns(*p) && *p == cerastes_old(*p) + 1)
{
    *p += 1;
}

// an unknown as the condition of `?:` takes the first arm, whichever path the program took
int was_positive(int* const p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == 0)
    CERASTES_ENSURES(r, cerastes_old(*p) > 0 ? r == 1 : r == 0)
{
    const int r = *p > 0 ? 1 : 0;
    *p = 0;
    return r;
}

// an arm that is an unknown beside an arm that is not
void down(int* const n)
    CERASTES_REQUIRES(cerastes_owns(*n) && *n >= 0)
    CERASTES_ENSURES(cerastes_owns(*n) && (cerastes_old(*n) > 0 ? *n == cerastes_old(*n) - 1 : *n == 0))
{
    if (*n > 0) {
        *n -= 1;
    }
}

int main()
{
    int v = 41;
    inc(&v);
    int a = 5;
    int b = -5;
    const int one = was_positive(&a);
    const int zero = was_positive(&b);
    int n = 2;
    down(&n);
    int m = 0;
    down(&m);
    CERASTES_CHECK(v == 42 && one == 1 && zero == 0 && n == 1 && m == 0);
    return v == 42 && one == 1 && zero == 0 && n == 1 && m == 0 ? 0 : 1;
}
