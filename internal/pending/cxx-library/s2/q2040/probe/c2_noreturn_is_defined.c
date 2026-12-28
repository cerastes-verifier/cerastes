#include <cerastes.h>
#include <stdnoreturn.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if __noreturn_is_defined
    return 1;
#else
    return 2;
#endif
}
