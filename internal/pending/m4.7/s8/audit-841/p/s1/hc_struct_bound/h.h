#include <cerastes.h>
#include <stddef.h>
struct t { char c[N]; };
int get(void)
    CERASTES_ENSURES(r, r == (int)sizeof(struct t));
