#include <cerastes.h>
#include <string>
#define _LIBCPP_ABI_VERSION 1
CERASTES_BUILT_WITH_LIBCXX(21);
int size() CERASTES_ENSURES(r, r == 24) { return sizeof(std::string); }
int main() CERASTES_ENSURES(r, r == 0) { return size() == 24 ? 0 : 1; }
