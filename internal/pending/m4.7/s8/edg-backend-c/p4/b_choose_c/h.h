#include <cerastes.h>
#include <stddef.h>
unsigned long where(void)
    CERASTES_ENSURES(r, r == (__builtin_choose_expr(sizeof(buf) == 1, 1, 2)) && r <= 4);
