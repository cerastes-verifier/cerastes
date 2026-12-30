#include <utility>
#include <type_traits>
#include <iosfwd>
#include <vector>
#include <cerastes.h>
extern "C" int abs(int);
struct SC { const int c; };
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
namespace app { using std::ios_base; } struct app::ios_base { char a[sizeof(pair<short, decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::ios_base); }
