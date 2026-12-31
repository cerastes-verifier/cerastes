
#include <rx4_u8_direct.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef same<int> x1; typedef same<char> x2;

int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(same<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>); }
