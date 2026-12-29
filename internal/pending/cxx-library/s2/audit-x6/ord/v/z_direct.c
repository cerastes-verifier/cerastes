#include <cerastes.h>
#include <stddef.h>
#define FN(n) vec_##n
size_t FN(size)(size_t x) { return x; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
