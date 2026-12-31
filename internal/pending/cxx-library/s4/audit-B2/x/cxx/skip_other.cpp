#include <cerastes.h>
#include <string>
#ifdef _WIN32
CERASTES_BUILT_WITH_LIBCXX(21);
#endif
int main() CERASTES_ENSURES(r, r == 0) { return 0; }
