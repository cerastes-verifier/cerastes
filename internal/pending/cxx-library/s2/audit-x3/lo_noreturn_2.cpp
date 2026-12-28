#include <cerastes.h>
#include <stdnoreturn.h>
int main()
    CERASTES_ENSURES(r, r == 2)
{
#ifdef noreturn
    return 2;
#else
    return 1;
#endif
}
