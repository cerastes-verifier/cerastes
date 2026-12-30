#include <map>
#include <string>
#include <cerastes.h>
typedef int (*Op)(int, int); typedef std::map<std::string, Op> T; typedef std::map<char, int (*)(int lhs, int rhs)> U;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
