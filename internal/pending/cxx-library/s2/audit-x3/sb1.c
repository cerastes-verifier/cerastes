#include <cerastes.h>
#include <stdbit.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return (int)stdc_count_ones(5u) == 2;
}
