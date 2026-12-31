#include <cerastes.h>
#include <string>
CERASTES_BUILT_WITH_LIBSTDCXX(16);
#undef _GLIBCXX_DEBUG
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
