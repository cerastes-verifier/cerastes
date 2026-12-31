#include <cerastes.h>
#include <string>
int size() CERASTES_ENSURES(r, r == 32) { [[cerastes::check([]{ CERASTES_BUILT_WITH_LIBSTDCXX(16); return true; }())]]; return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 32 ? 0 : 1; }
