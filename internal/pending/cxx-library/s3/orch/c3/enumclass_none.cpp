#include <vector>
#include <list>
#include <array>
#include <cerastes.h>
enum class Shape { round }; struct circle { int r; }; typedef std::vector<circle> V; int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(V*); }
