namespace lib { struct fwd; namespace det { struct in; } }
#include <rx4_b2_nested_only.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef lib::det::same<int> x1; typedef lib::det::same<char> x2;
struct lib::det::in { char a[sizeof(same<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; }; struct lib::fwd { lib::det::in x; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(lib::fwd); }
