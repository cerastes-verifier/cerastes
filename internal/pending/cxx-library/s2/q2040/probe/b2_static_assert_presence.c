#include <cerastes.h>
#include <assert.h>
#define S(x) #x
#define XS(x) S(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#ifdef static_assert
    return 1;
#else
    return 2;
#endif
}
