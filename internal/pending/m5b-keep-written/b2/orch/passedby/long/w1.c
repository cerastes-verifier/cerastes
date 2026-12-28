#include <cerastes.h>
#include <n.h>
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef FOUND2
    return 1;
#else
    return 0;
#endif
}
int main(void) { return f(); }
