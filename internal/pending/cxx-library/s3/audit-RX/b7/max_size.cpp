#include <utility>
#include <memory>
#include <string>
#include <cerastes.h>
typedef std::pair<short, int> e5;
namespace app { struct max_size { int x; }; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, app::max_size>); }
