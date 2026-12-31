#include <vector>
#include <list>
#include <array>
#include <cerastes.h>
struct K { int r; }; struct app { int K(); }; typedef std::vector<struct K> W; typedef std::vector<K> V; int f() CERASTES_ENSURES(r, r == 8) { return (int)sizeof(V*); }
