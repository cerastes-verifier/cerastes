#include <vector>
#include <cerastes.h>
int N; struct V { int x; }; int g(int V) { return V; } typedef std::vector<struct V> A;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
