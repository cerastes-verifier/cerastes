#include <cerastes.h>
int f() [[cerastes::ensures(r, r == 2)]];
int f() { enum E { k = ({ int r = 1; CERASTES_GHOST(r = 2); r; }) }; struct M { char c[k]; }; return (int) sizeof(M); }
