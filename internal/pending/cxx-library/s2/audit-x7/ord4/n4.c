#include <cerastes.h>
#include <limits.h>
#define S8(X) X(i8, SCHAR_MAX)
#define S16(X) X(i16, SHRT_MAX)
#define ALL(X) S8(X) S16(X)
#define MAXFN(n, m) static int max_##n(void) { return m; }
ALL(MAXFN)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
