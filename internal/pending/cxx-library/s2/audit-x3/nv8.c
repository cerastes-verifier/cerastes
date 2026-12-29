#include <cerastes.h>
#include <stdbit.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return sizeof(__pacify_uint8(1)) == 1;
}
