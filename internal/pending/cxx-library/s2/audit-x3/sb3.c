#include <cerastes.h>
#include <stdckdint.h>
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int r; return ckd_add(&r, 1, 2) == 0 && r == 3;
}
