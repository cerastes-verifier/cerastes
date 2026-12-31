namespace __gnu_sequential { struct fwd; }
#include <utility>
#include <type_traits>
#include <parallel/base.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef std::pair<short, int> e5; typedef std::pair<short, char> e6;
namespace __gnu_sequential { struct fwd { char a[sizeof(pair<short, decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; }; } typedef __gnu_sequential::fwd TT;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(TT); }
