
#include <rx4_q_header_dir_global.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef lib::same<int> x1; typedef lib::same<char> x2;
struct mine { char a[sizeof(same<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; }; namespace q { typedef mine fwd; } namespace lib2 = q;
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(mine); }
