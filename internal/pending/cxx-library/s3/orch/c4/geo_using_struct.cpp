#include <vector>
#include <cerastes.h>
enum class Shape { circle }; using Shape::circle; namespace geo { struct circle { int r; }; } typedef std::vector<struct geo::circle> V; int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(V*); }
