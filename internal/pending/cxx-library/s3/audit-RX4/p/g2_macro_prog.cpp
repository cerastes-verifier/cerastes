namespace lib { struct fwd; }
#define BODY template <class T> struct same { T a; };
#include <rx4_g2_macro_prog.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef lib::same<int> x1; typedef lib::same<char> x2;
struct lib::fwd { char a[sizeof(same<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(lib::fwd); }
