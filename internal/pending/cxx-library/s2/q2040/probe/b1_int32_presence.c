#include <cerastes.h>
#include <stdatomic.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef INT32_MAX
    return 1;
#else
    return 2;
#endif
}
