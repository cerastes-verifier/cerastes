#include <cerastes.h>
template<int N> struct A { char c[N]; };
int f() [[cerastes::ensures(r, r == 2)]];
int f() { return (int) sizeof(A<({ int r = 1; CERASTES_GHOST(r = 2); r; })>); }
