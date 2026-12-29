#include <cerastes.h>
enum { bit_DE = 1, bit_DS = 2 };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return bit_DE;
}
