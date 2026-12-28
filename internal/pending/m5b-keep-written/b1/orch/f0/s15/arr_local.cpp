#include <string>
#include <cerastes.h>

static int g;
int* f(int i) CERASTES_REQUIRES(i == 0) CERASTES_ENSURES(r, r == nullptr) { int* const T[2] = {(int*)(sizeof(std::string) - 24), &g}; return T[i]; }
