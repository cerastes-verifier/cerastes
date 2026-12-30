#include <utility>
#include <memory>
#include <string>
#include <cerastes.h>
typedef std::pair<short, int> e5;
namespace app { struct is_always_lock_free { int x; }; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, app::is_always_lock_free>); }
