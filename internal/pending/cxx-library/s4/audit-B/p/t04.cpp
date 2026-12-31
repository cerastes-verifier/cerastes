#include <cerastes.h>
#include <cstddef>
template <class T> int g(T t) { if constexpr (sizeof(T) == 1) { CERASTES_BUILT_WITH_LIBSTDCXX(16); } return 0; }
int main() { return g(1); }
