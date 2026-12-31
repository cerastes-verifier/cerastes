#include <vector>
#include <map>
#include <string>
#include <utility>
#include <cerastes.h>
struct node { int v; }; int g(int node) CERASTES_REQUIRES(node == 1) { return node; } std::vector<node>* h(int k) CERASTES_REQUIRES(k == 1) { return nullptr; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
