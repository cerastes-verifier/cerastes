
#include <rx4_u9_innermost.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
using namespace app; typedef same<int> x1; typedef same<char> x2;
struct mine { char a[sizeof(same<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(mine); }
