#include <cerastes.h>
#include <limits.h>
static void sink(const char* text, int v) { (void)text; (void)v; }
#define LOGF(...) sink(__VA_ARGS__)
#define TBL(X) X(one, LOGF("%d", 1), INT_MAX) X(two, LOGF("%d", 2), SHRT_MAX)
#define ROW(n, act, m) static int fnx_##n(void) { act; return m; }
TBL(ROW)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
