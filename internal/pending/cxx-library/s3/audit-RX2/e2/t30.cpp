#include <vector>
#include <map>
#include <cerastes.h>
struct next { int x; }; struct end { int x; }; struct size { int x; }; struct data { int x; }; struct first { int x; }; using A = std::vector<next>; using B = std::map<end, size>; using C = std::vector<data>; using D = std::vector<first>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
