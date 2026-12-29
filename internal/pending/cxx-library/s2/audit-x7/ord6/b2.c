#include <cerastes.h>
#include <limits.h>
static int largest(int p, int q, int s) { return p > q ? (p > s ? p : s) : (q > s ? q : s); }
#define MAX3(...) largest(__VA_ARGS__)
#define TBL(X) X(lo, 0, SHRT_MAX) X(hi, MAX3(1, 2, 3), INT_MAX)
#define ROW(n, d, m) static int defnx_##n(void) { return d < m ? d : m; }
TBL(ROW)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
