#include <cerastes.h>
#include <vector>
template <class T> void f() { CERASTES_BUILT_WITH_LIBSTDCXX(MAJOR); } template <class T> struct S { CERASTES_BUILT_WITH_LIBSTDCXX(MAJOR); };
int main() { return 0; }
