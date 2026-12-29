#include <cerastes.h>
#include <stdbit.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
#if __pacify_uint8(300) == 300
    return 2;
#else
    return 1;
#endif
}
