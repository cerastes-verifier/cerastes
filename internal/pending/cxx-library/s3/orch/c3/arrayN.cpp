#include <vector>
#include <list>
#include <array>
#include <cerastes.h>
const int N = 3; typedef std::array<int, N> A; int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(A*); }
