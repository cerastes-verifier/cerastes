#include <cerastes.h>
#include <math.h>
#define FN(T, n) T##_##n
int FN(vec, size)(void) { return 1; }
#define APPLY(f, x) f(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
