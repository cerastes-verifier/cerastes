#include <cerastes.h>
#include <limits.h>
#define G(a) a a ## 0
#define H(a) 0 * G(a)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
