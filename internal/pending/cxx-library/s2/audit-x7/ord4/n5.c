#include <cerastes.h>
#include <limits.h>
#define INTS(F) F(i32, INT_MAX)
#define ALL(F) INTS(F) F(i8, SCHAR_MAX)
#define MAXFN(n, m) static int max_##n(void) { return m; }
ALL(MAXFN)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
