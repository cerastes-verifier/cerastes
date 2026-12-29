#include <cerastes.h>
#include <limits.h>
#define C2(a, b) a##b
#define CAT(a, b) C2(a, b)
enum { K = CAT(SHRT_MAX, 0) == 327670 };
#undef C2
#define C2(a, b) a + b
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return K;
}
