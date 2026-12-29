#include <cerastes.h>
#include <stdnoreturn.h>
int main()
    CERASTES_ENSURES(r, r == 1)
{
#ifdef noreturn
    return 2;
#else
    return 1;
#endif
}
