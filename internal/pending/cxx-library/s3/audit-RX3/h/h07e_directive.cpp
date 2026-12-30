namespace __gnu_debug { struct fwd; }
#include <utility>
#include <type_traits>
#include <debug/safe_sequence.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef __gnu_debug::_Equal_to<int> x1; typedef __gnu_debug::_Equal_to<char> x2;
using namespace __gnu_debug; namespace app { struct fwd2 { char a[sizeof(_Equal_to<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; }; } namespace __gnu_debug { typedef app::fwd2 fw3; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(app::fwd2); }
