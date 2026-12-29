#include <cerastes.h>
#include <limits.h>
#define COLOR_RED 1, 2, 3
#define TBL(X) X(lo, 0, SHRT_MAX) X(hi, 1, INT_MAX)
#define ROW(n, d, m) static int def_##n(void) { return d < m ? d : m; }
TBL(ROW)
static int rgb[3] = { COLOR_RED };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
