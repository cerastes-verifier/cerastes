#include <cerastes.h>
namespace N { inline namespace v1 { int g(bool p) CERASTES_ENSURES(r, r == 4) { return 4; }
} }
using namespace N::v1;
int g(char* p) CERASTES_ENSURES(r, r == 1) { return 1; }
int main() CERASTES_ENSURES(r, r == 1) { return g("ab"); }
