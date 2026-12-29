#include <cerastes.h>
#include <stdatomic.h>
int main()
    CERASTES_ENSURES(r, r == 1)
{
#ifdef atomic_load
    return 2;
#else
    return 1;
#endif
}
