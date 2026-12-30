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
namespace app { using namespace std; } namespace app { typedef pair<short, common_type_t<is_trivial<SC>, true_type, char>> T; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(app::T); }
