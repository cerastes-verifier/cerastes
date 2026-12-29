#include <cerastes.h>
#include <limits.h>
#define FOR_EACH_TYPE(X) X(int, i, INT_MAX) X(long, l, LONG_MAX)
#define DECL_ADD(T, s, m) static int add_ok_##s(T a, T b) { return a >= 0 && b >= 0 && a <= m - b; }
#define DECL_MUL(T, s, m) static int mul_ok_##s(T a, T b) { return a > 0 && b > 0 && a <= m / b; }
FOR_EACH_TYPE(DECL_ADD)
FOR_EACH_TYPE(DECL_MUL)
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
