#include <cerastes.h>
#include <stddef.h>
#define ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))
#define SIZE_T_MAX ((size_t)-1)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    int v[4] = {1, 2, 3, 4};
    return ARRAY_SIZE(v) == 4 && v[0] == 1;
}
