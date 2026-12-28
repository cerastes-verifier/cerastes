#include <cerastes.h>
#include <limits.h>
#undef LONG_MAX
#define LONG_MAX 5
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return LONG_MIN != -6;
}
