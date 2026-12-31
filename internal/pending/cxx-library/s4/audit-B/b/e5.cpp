#include <cerastes.h>
#include <vector>
template <class T> int g(T) { CERASTES_BUILT_WITH_LIBSTDCXX(MAJOR); return 0; } int u = g(1);
int main() { return 0; }
