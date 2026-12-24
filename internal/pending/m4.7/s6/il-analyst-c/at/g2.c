#include <cerastes.h>
#include <stddef.h>
int *f(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s_c;
    return &__builtin_choose_expr(1, s_c, s_c);
}
