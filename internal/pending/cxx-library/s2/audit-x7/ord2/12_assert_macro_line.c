#include <cerastes.h>
#include <limits.h>
#include <assert.h>
#define CHECK_EQ(a, b) assert((a) == (b))
#define FIELD(o, f) (o.m_##f)
struct s { int m_x; };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct s v = { INT_MAX };
    CHECK_EQ(FIELD(v, x), INT_MAX);
    return 1;
}
