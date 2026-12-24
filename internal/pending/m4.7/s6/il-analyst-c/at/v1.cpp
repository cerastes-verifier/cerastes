#include <cerastes.h>
#include <stddef.h>
template <int &R> int *t_ret()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    return &R;
}
int *targ_ret()
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
    static int s_targ_ret;
    return t_ret<s_targ_ret>();
}
