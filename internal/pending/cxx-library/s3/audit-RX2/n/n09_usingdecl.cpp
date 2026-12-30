#include <utility>
#include <type_traits>
#include <iterator>
#include <memory>
#include <vector>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
int  pick(char (*)[1]);
char pick(char (*)[2]);
namespace app { using std::pair; using std::common_type_t; } typedef app::pair<short, app::common_type_t<std::is_trivial<SC>, std::true_type, char>> T;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(T); }
