#include <cerastes.h>
#include <limits.h>
struct h { int h_len; };
#define ID(x) (x)
#define HDR(p, f) (p.h_##f)
static int f(struct h v) { return ID(INT_MAX - HDR(v, len) >= 0); }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
