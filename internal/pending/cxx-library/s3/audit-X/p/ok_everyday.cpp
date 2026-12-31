#include <utility>
#include <type_traits>
#include <memory>
#include <vector>
#include <string>
#include <functional>
#include <map>
#include <cerastes.h>
extern "C" long imaxabs(long);
long k;
struct SC { const int c; };
typedef std::remove_const_t<int> earlier; typedef std::remove_const_t<char> earlier2;
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
enum class Side { left, right }; struct point { int x; }; struct sample { int v; };
namespace app { struct error { int code; }; typedef std::vector<error> errors; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 1) { return n; }
