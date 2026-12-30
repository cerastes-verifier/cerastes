#include <vector>
#include <map>
#include <string>
#include <utility>
#include <cerastes.h>
struct node { int v; }; int g(int nod) CERASTES_REQUIRES(nod == 1) { return nod; } int h(int k) CERASTES_REQUIRES(k == 1) { return (int)sizeof(std::vector<node>); }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
