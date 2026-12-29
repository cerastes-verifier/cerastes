#include <cerastes.h>
#include <limits.h>
#define UNSIGNED_TYPES(X) X(u8, UCHAR_MAX) X(u16, USHRT_MAX)
#define MAXFN(n, m) static int max_##n(void) { return m; }
UNSIGNED_TYPES(MAXFN)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
