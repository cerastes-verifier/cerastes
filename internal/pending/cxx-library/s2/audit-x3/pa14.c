#include <cerastes.h>
#include <limits.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
enum { K = CAT(SHRT_MAX, 0) == 327670 };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return K;
}
