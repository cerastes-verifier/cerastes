#include <vector>
#include <list>
#include <array>
#include <cerastes.h>
typedef std::array<int, 3> A; int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(A*); }
