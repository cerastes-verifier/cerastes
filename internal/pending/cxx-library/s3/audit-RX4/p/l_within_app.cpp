namespace app { namespace lib { struct fwd; }
#include <rx4_l_within_app.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
}
namespace lib = app::lib;
typedef lib::same<int> x1; typedef lib::same<char> x2;
struct lib::fwd { char a[sizeof(same<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(lib::fwd); }
