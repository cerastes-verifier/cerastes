#include <utility>
#include <type_traits>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
namespace app { struct T { char a[sizeof(std::pair<short, decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; }; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(app::T); }
