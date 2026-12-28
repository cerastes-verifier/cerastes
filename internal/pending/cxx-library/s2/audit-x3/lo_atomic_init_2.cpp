#include <cerastes.h>
#include <stdatomic.h>
int main()
    CERASTES_ENSURES(r, r == 2)
{
#ifdef atomic_init
    return 2;
#else
    return 1;
#endif
}
