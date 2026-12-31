#include <utility>
#include <type_traits>
#include <debug/safe_sequence.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef __gnu_debug::_Equal_to<int> x1; typedef __gnu_debug::_Equal_to<char> x2;
struct T { char a[sizeof(__gnu_debug::_Equal_to<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; }; namespace __gnu_debug { typedef T fwd; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(__gnu_debug::fwd); }
