#include <cerastes.h>
#include <limits.h>
#include <stdint.h>
#define C2(a, b) a##b
#define A(x) C2(INT64_C(x), 0)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
