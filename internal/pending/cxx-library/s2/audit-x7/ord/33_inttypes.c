#include <cerastes.h>
#include <inttypes.h>
#include <stdio.h>
#define LIMIT(n) INT##n##_MAX
#define CHECK_RANGE(v, n) ((v) >= INT##n##_MIN && (v) <= INT##n##_MAX)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CHECK_RANGE(3, 32) && LIMIT(16) == 32767;
}
