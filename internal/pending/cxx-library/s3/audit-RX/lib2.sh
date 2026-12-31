nm() { # nm <file> <name> <headers..>
 f=$1; n=$2; shift 2; { for h in "$@"; do echo "#include <$h>"; done; cat <<X
#include <cerastes.h>
typedef std::pair<short, int> e5;
namespace app { struct $n { int x; }; }
int f(int n) CERASTES_REQUIRES(n == 1) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::pair<short, app::$n>); }
X
 } > $f; }
