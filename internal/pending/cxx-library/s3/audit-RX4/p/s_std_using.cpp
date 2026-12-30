namespace lib { struct fwd; }
#include <rx4_s_std_using.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef lib::_Equal_to<int> x1; typedef lib::_Equal_to<char> x2;
struct lib::fwd { char a[sizeof(_Equal_to<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(lib::fwd); }
