#include <string>
#include <cerastes.h>

static int g;
static int h;
int* f(int i) CERASTES_REQUIRES(i == 0) CERASTES_ENSURES(r, r == &g) { int* const T[2] = {(sizeof(std::string) == 24) ? &g : &h, nullptr}; return T[i]; }
