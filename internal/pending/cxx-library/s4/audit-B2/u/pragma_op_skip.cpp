#include <cerastes.h>
#include <string>
#ifndef __CERASTES__
_Pragma("push_macro(\"_GLIBCXX_DEBUG\")")
#endif
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
