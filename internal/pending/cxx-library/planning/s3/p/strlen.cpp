#include <cstring>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 3) { return (int)std::strlen("abc"); }
