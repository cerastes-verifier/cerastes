#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#define FIELD(n) m_##n
struct P { int FIELD(x); };
int inc(struct P p)
    CERASTES_REQUIRES(p.m_x < INT_MAX)
    CERASTES_ENSURES(r, r == p.FIELD(x) + 1)
{
    assert(p.FIELD(x) < 2147483647);
    return p.FIELD(x) + 1;
}
int main(void) { return 0; }
