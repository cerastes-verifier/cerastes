#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#define SAT(n) static int##n##_t sat_##n(long v) { return v > INT##n##_MAX ? INT##n##_MAX : v < INT##n##_MIN ? INT##n##_MIN : (int##n##_t)v; }
SAT(8)
SAT(16)
SAT(32)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
