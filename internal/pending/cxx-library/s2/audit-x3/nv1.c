#include <cerastes.h>
#include <stdbit.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return __pacify_uint8(300) == 44;
}
