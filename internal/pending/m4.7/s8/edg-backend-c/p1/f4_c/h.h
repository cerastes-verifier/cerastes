#include <cerastes.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x > 0 ? 1 : 0; }
static int dec(int x) { return x > 0 ? 0 : 1; }
static unop const tab[] = {inc, dec};
unop get(void)
    CERASTES_ENSURES(r, r == tab[0]);
