#include <cerastes.h>
#include <limits.h>
#define FIELD(n) m_##n
struct P { int FIELD(x); };
int inc(struct P p)
    CERASTES_REQUIRES(p.m_x < INT_MAX && p.FIELD(x) > 0)
    CERASTES_ENSURES(r, r == p.m_x + 1)
{
    return p.m_x + 1;
}
int main(void) { return 0; }
