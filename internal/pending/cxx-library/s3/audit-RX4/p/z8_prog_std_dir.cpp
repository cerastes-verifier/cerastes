#include <rx4_z8.h>
namespace std { using namespace libz; }
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef libz::same<int> w1; typedef libz::same<char> w2;
using namespace std;
struct mine { char a[sizeof(same<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(mine); }
