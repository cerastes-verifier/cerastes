#include <string>
#include <cerastes.h>

static int g;
static int h;
int* const T[2] = {(sizeof(std::string) == 24) ? &g : &h, nullptr};
int* f() CERASTES_ENSURES(r, r == &g) { return T[0]; }
