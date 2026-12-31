#include <cerastes.h>
#include <string>
_Pragma("push_macro(\"_GLIBCXX_DEBUG\")")
_Pragma("pop_macro(\"_GLIBCXX_DEBUG\")")
CERASTES_BUILT_WITH_LIBSTDCXX(16);
int size() CERASTES_ENSURES(r, r == 32) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
