#include <string>
#include <cerastes.h>

static int g;
int* const T[1][2] = {{(int*)(sizeof(std::string) - 24), &g}};
int* f() CERASTES_ENSURES(r, r == nullptr) { return T[0][0]; }
