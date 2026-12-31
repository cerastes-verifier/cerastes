#include <vector>
#include <map>
#include <cerastes.h>
namespace app { struct next { int x; }; struct end { int x; }; struct size { int x; }; struct data { int x; }; struct is_open { int x; }; } using A = std::vector<app::next>; using B = std::map<app::end, app::size>; using C = std::vector<app::data>; using D = std::vector<app::is_open>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
