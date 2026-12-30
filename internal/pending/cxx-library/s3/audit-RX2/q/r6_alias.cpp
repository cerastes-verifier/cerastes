#include <utility>
#include <type_traits>
#include <iosfwd>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, char> first;
namespace st = std;
class st::ios_base { public: char a[sizeof(pair<short, common_type_t<is_trivial<SC>, true_type, char>>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(std::ios_base); }
