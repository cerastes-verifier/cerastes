namespace lib { struct fwd; } namespace lib { enum class E : int; }
#include <rx4_n_enum.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
typedef lib::same<int> x1; typedef lib::same<char> x2;
enum class lib::E : int { a = sizeof(same<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>) }; struct lib::fwd { char a[(int)lib::E::a]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(lib::fwd); }
