#include <memory>
#include <cstdio>
#include <cerastes.h>
typedef std::unique_ptr<std::FILE, int (*)(std::FILE*)> F;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
