#include <cerastes.h>
#include <climits>
#include <cassert>
#define FIELD(n) m_##n
struct P { int FIELD(x); };
int inc(P p)
    CERASTES_REQUIRES(p.FIELD(x) < INT_MAX)
    CERASTES_ENSURES(r, r == p.m_x + 1)
{
    return p.m_x + 1;
}
int main() { return 0; }
