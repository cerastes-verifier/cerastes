#include <cerastes.h>
#include <limits.h>
#define PARAM_LIST(P) P(rate, int, 1, INT_MAX, 10) P(depth, short, 0, SHRT_MAX, 2)
#define P_FIELD(n, t, lo, hi, d) t n;
#define P_CHECK(n, t, lo, hi, d) if (c.n < lo || c.n > hi) { return 0; }
#define P_SETTER(n, t, lo, hi, d) static struct cfg set_##n(struct cfg c, t v) { if (v >= lo && v <= hi) { c.n = v; } return c; }
struct cfg { PARAM_LIST(P_FIELD) };
static int valid(struct cfg c) { PARAM_LIST(P_CHECK) return 1; }
PARAM_LIST(P_SETTER)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
