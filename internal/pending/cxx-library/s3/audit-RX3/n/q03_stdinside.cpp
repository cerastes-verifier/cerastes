namespace __gnu_debug { struct fwd; }
#include <utility>
#include <type_traits>
#include <debug/safe_sequence.h>
#include <cerastes.h>
extern "C" int abs(int);
std::pair<short, int>  pick(char (*)[1]);
std::pair<short, char> pick(char (*)[2]);
typedef __gnu_debug::_Equal_to<std::pair<short, int>> x1; typedef __gnu_debug::_Equal_to<std::pair<short, char>> x2;
struct __gnu_debug::fwd { char a[sizeof(_Equal_to<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(__gnu_debug::fwd); }
