#include <vector>
#include <cerastes.h>
typedef std::vector<int> V; typedef std::vector<V> W; struct circle { int r; }; int circle2; typedef std::vector<circle> C; int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(W*); }
