#include <cerastes.h>
#include <limits.h>
#define SIGNED_TYPES(X) X(i8, SCHAR_MAX) X(i16, SHRT_MAX)
#define UNSIGNED_TYPES(X) X(u8, UCHAR_MAX) X(u16, USHRT_MAX)
#define ALL_TYPES(X) SIGNED_TYPES(X) UNSIGNED_TYPES(X)
#define MAXFN(n, m) static int max_##n(void) { return m; }
ALL_TYPES(MAXFN)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
