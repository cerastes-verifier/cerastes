#include <cerastes.h>
#define FN(T, n) T##_##n
int FN(vec, size)(int x) { return 1; }
int f(int x) { return FN(vec, size)(x); }
int g(int x) { return f(x); }
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
