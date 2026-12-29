#include <cerastes.h>
#define FN(T, n) T##_##n
int FN(vec, size)(int f) { return f; }
#define APPLY(f, x) f(x)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
