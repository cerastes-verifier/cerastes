#include <cerastes.h>
#include <assert.h>
#include <limits.h>
#define FIELD(o, f) (o.m_##f)
struct s { int m_x; };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct s v = { 3 };
    assert(FIELD(v, x) < INT_MAX);
    assert(FIELD(v, x) == 3 && FIELD(v, x) != INT_MIN);
    return 1;
}
