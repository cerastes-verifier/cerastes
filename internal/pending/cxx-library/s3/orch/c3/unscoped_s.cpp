#include <vector>
#include <cerastes.h>
enum Shape { circle }; struct circle { int r; }; typedef std::vector<struct circle> C; int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(C*); }
