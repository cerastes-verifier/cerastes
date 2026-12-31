#include <vector>
#include <list>
#include <array>
#include <cerastes.h>
enum class Shape { circle }; struct circle { int r; }; typedef std::vector<struct circle> V; int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(V*); }
