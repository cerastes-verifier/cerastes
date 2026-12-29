#include <cerastes.h>
#include <assert.h>
#ifndef static_assert
#define static_assert _Static_assert
#endif
static_assert(sizeof(int) == 4, "int");
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
