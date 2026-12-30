#include <vector>
#include <map>
#include <string>
#include <utility>
#include <cerastes.h>
struct S { int x; }; int g(int n) CERASTES_REQUIRES(n == 1) { S S = {n}; return S.x; } typedef std::pair<S, int> V;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
