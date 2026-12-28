#include <cerastes.h>
#include <assert.h>
#include <limits.h>
#define FIELD(n) m_##n
#define MIN(a, b) ((a) < (b) ? (a) : (b))
struct P { int FIELD(x); };
int inc(struct P p)
    CERASTES_REQUIRES(p.m_x > 0)
{
    return MIN(p.FIELD(x), INT_MAX);
}
int main(void) { return 0; }
