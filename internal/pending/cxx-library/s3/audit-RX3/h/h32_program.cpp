#include <utility>
#include <type_traits>
#include <iosfwd>
#include <cerastes.h>
struct SC { const int c; };
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6; typedef std::remove_const_t<char> e7;
namespace app { struct s { char a[sizeof(std::pair<short, std::common_type_t<std::is_trivial<SC>, std::true_type, char>>)]; }; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(app::s); }
