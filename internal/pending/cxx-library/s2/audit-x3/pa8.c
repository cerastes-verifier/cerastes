#include <cerastes.h>
#include <limits.h>
#include <sys/cdefs.h>
#define A(x) __CONCAT(x, 0)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return A(SHRT_MAX) == 327670;
}
