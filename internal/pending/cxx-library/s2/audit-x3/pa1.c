#include <cerastes.h>
#include <limits.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define V SHRT_MAX
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return CAT(V, 0) == 327670;
}
