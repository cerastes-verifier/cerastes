#include <cerastes.h>
#include <assert.h>
#define CHECK(c) assert(c)
#define FIELD(o, f) (o.m_##f)
struct s { int m_x; };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    struct s v = { 3 };
    CHECK(FIELD(v, x) == 3);
    return 1;
}
