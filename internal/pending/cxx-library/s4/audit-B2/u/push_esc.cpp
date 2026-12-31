#include <cerastes.h>
#include <string>
#pragma push_macro("_GLIBCXX\137DEBUG")
#pragma pop_macro("_GLIBCXX\137DEBUG")
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
