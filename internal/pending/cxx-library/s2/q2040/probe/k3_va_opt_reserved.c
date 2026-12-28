#include <cerastes.h>
#include <assert.h>
#define N_(a, b, c, ...) c
#define EMPTY_(...) N_(__VA_OPT__(, ) 0, 1, 0)
#define IS_EMPTY(x) EMPTY_(x)
int main(void)
    CERASTES_ENSURES(r, r == 0)
{
    return IS_EMPTY(__THROW);
}
