#include <string>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 32) { return (int)sizeof(std::string); }
