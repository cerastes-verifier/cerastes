#include <cerastes.h>
#include <limits.h>
int main(void)
    CERASTES_ENSURES(r, r == 5)
{
    return 5;
}
