#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define MEMBER(n) CAT(m_, n)
struct s { int m_x; };
int f(struct s* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_REQUIRES(p->MEMBER(x) < INT_MAX)
{
    assert(p->MEMBER(x) < INT_MAX);
    return 1;
}
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
