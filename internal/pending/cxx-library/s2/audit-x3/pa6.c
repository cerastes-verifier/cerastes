#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#define A(x) INT64_C(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return A(SHRT_MAX) == 32767;
}
