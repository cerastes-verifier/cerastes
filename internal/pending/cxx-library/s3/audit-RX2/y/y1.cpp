#include <third.h>
#include <utility>
#include <cerastes.h>
typedef std::pair<short, char> e6;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::pair<short, third_t>); }
