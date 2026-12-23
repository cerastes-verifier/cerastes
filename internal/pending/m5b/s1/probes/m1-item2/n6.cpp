#include <cerastes.h>
int f() [[cerastes::ensures(r, r == 2)]];
int f() { struct L { int m = ({ int r = 1; CERASTES_GHOST(r = 2); r; }); }; L l; return l.m; }
