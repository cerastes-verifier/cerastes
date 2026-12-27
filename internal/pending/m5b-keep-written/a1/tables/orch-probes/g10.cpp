#include <cerastes.h>
enum E { A = 1, B = 2 };
int f(int n)
    CERASTES_ENSURES(r, r == 2)
{
    return _Generic(n, int: B, default: A);
}
