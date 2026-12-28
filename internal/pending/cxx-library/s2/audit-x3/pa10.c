#include <cerastes.h>
#include <limits.h>
#define N_32767 1
#define N_0x7fff 2
#define DISP(x) N_ ## x
#define CALL(m, ...) m(__VA_ARGS__)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CALL(DISP, SHRT_MAX);
}
