#include <cerastes.h>
#include <cstddef>
#ifdef __CERASTES__
#define CHECK_BUILD 1
#endif
#ifdef CHECK_BUILD
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#endif
int main() { return 0; }
