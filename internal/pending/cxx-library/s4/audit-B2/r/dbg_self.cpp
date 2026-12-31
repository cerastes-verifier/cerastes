#include <cerastes.h>
#include <vector>
#define _GLIBCXX_DEBUG _GLIBCXX_DEBUG
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int size() CERASTES_ENSURES(r, r == 24) { return sizeof(std::vector<int>); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 24 ? 0 : 1; }
