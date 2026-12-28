#include <string>
#include <cerastes.h>

static int g;
int* f() CERASTES_ENSURES(r, r == nullptr) { static int* const T[2] = {(int*)(sizeof(std::string) - 24), &g}; return T[0]; }
