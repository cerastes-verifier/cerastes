#include <cerastes.h>
#include <limits.h>
#define N_32767 1
#define N_0x7fff 2
#define C2(a, b) a##b
#define CAT(a,b) C2(a,b)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(N_, SHRT_MAX);
}
