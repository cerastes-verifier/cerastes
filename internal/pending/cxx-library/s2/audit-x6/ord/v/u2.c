#include <cerastes.h>
#define FN(T, n) T##_##n
int FN(vec, size)(void) { return 1; }
int f(void) { return FN(vec, size)(); }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
