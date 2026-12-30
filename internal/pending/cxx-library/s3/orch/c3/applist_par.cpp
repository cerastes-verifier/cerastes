#include <list>
#include <cerastes.h>
namespace app { static int list; }
int f(int n) CERASTES_REQUIRES(cerastes::owns(app::list)) CERASTES_ENSURES(cerastes::owns(app::list)) { return (app::list < n) && n > 0; }
