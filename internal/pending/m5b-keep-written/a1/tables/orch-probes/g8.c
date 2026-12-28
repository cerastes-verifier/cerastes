#include <cerastes.h>
enum E { A = 1, B = 2 };
int f(void)
    CERASTES_ENSURES(r, r == 2)
{
    return _Generic(sizeof(int), unsigned long: B, default: A);
}
