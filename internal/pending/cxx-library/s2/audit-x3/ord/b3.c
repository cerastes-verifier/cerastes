#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#define FIELD(n) m_##n
struct P { int FIELD(x); };
int inc(struct P p)
    CERASTES_REQUIRES(p.m_x < INT_MAX)
{
    assert(p.FIELD(x) < 2147483647);
    return p.m_x + 1;
}
int main(void) { return 0; }
