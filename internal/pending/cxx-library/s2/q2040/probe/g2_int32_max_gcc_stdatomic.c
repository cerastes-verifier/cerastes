#include <cerastes.h>
#include <stdatomic.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if defined(INT32_MAX)
    return 1;
#else
    return 2;
#endif
}
