#include <string>
#include <cerastes.h>

static int g;
int* f() CERASTES_ENSURES(r, r == nullptr) { return (int*)(sizeof(std::string) - 24); }
