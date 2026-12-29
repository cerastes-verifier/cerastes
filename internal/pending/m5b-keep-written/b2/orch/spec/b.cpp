#include <cerastes.h>
template<class T> struct X { int a; };
int f() CERASTES_ENSURES(r, r == 0) { return 0; }
