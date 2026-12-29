#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#define GET(o, f) o.f_##f
struct s { int f_a; int f_b; };
static int h(struct s v) { assert(GET(v, a) <= SHRT_MAX && GET(v, b) >= SHRT_MIN); return 1; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
