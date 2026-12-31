#include <list>
#include <cerastes.h>
namespace app { static int lst; }
int f(int n) CERASTES_REQUIRES(cerastes::owns(app::lst)) CERASTES_ENSURES(cerastes::owns(app::lst)) { return app::lst < n && n > 0; }
