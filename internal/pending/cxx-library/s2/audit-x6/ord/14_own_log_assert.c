#include <cerastes.h>
#include <limits.h>
#undef assert
#define assert(c) ((void)0)
#ifdef NDEBUG
#endif
static int log(int x) CERASTES_ENSURES(r, r == x) { return x; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    assert(1);
    return log(1);
}
