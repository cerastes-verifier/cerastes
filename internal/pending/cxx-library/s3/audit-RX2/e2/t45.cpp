#include <vector>
#include <cerastes.h>
struct S { int v; }; int g(int n) CERASTES_REQUIRES(n == 1) { S S = {n}; return S.v; } typedef std::vector<S> A;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
