#include <cerastes.h>
#include <stddef.h>
#define FN(T, n) T##_set_##n
size_t FN(vec, size)(size_t x) { return x; }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
