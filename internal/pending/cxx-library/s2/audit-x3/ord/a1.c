#include <cerastes.h>
#include <limits.h>
#define FIELD(n) m_##n
struct P { int FIELD(x); };
int inc(const struct P *p)
    CERASTES_REQUIRES(p != 0 && cerastes_whole(p))
    CERASTES_REQUIRES(p->FIELD(x) < INT_MAX)
    CERASTES_ENSURES(r, r == p->FIELD(x) + 1)
{
    return p->FIELD(x) + 1;
}
int main(void) { return 0; }
