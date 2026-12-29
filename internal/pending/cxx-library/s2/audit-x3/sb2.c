#include <cerastes.h>
#include <stdbit.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    unsigned x = 5; unsigned y = stdc_bit_floor(x++); return x == 6 && y == 4;
}
