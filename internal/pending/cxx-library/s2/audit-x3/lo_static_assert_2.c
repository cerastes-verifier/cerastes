#include <cerastes.h>
#include <assert.h>
int main(void)
    CERASTES_ENSURES(r, r == 2)
{
#ifdef static_assert
    return 2;
#else
    return 1;
#endif
}
