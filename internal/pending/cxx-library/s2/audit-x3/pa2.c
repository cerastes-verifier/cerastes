#include <cerastes.h>
#include <limits.h>
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)
#define OPEN CAT(

int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return OPEN SHRT_MAX, 0) == 327670;
}
