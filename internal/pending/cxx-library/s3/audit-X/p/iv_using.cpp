#include <cerastes.h>
namespace app { using cerastes::old; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == app::old<unsigned char>(n)) { return 1; }
