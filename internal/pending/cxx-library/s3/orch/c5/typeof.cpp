#include <string>
#include <utility>
#include <cerastes.h>
int f() CERASTES_ENSURES(r, r == 32) { return (int)sizeof(__typeof__(std::string())); }
