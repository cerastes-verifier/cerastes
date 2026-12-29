#include <cerastes.h>
int f(int n) CERASTES_ENSURES(r, r == (int)cerastes::old<char>(n)) { return n; }
