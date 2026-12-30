namespace app { namespace lib { struct fwd; } }
#include <rx4_r3_prog_dir_nested.h>
#include <cerastes.h>
extern "C" int abs(int);
int  pick(char (*)[1]);
char pick(char (*)[2]);
using namespace app; typedef app::lib::same<int> x1; typedef app::lib::same<char> x2; using namespace lib;
struct mine { char a[sizeof(same<decltype(pick((char (*)[1 + noexcept(abs(0))])nullptr))>)]; };
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 4) { return (int)sizeof(mine); }
