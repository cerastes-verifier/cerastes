#include <cerastes.h>
int f() [[cerastes::ensures(r, r == 3)]];
int f() { struct L { unsigned b : ({ int r = 1; CERASTES_GHOST(r = 2); r; }); }; L l; l.b = 3; return (int) l.b; }
