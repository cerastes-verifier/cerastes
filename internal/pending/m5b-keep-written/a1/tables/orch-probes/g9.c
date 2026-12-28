#include <cerastes.h>
enum E { A = 1, B = 2 };
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
    return __builtin_choose_expr(1, A, B);
}
