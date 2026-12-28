#include <cerastes.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(__BOOL_WI, DTH__) == 1;
}
