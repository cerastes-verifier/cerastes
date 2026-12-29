#include <cerastes.h>
#define FN(T, n) T##_##n
int FN(vec, size)(int size, int type, int SIZE, int T, int DEFINED) { return 1; }
enum { a, b, c, d, e, g, h, i, j, k, l, m, n, o, p, q, r_, s, t, u, v, w, x, y, z };
int main(void)
    CERASTES_ENSURES(r, r == 1)
{
    return 1;
}
