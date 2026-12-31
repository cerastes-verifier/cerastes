#include <vector>
#include <map>
#include <cerastes.h>
struct value { int x; }; struct type { int x; }; struct key { int x; }; struct pointer { int x; }; using A = std::vector<value>; using B = std::map<key, type>; using C = std::vector<pointer>;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
