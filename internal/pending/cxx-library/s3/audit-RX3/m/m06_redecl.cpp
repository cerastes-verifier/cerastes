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
template <> struct std::pair<short, struct zz>; struct T { char a[sizeof(std::pair<short, decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(T); }
