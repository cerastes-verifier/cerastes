#include <vector>
#include <cerastes.h>
namespace app { struct value { int v; }; }
typedef std::vector<app::value> values;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
