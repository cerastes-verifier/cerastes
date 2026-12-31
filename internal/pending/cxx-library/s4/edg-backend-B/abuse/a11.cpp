#include <cstddef>
#include <cerastes.h>
#define P(a, b) a##b
P(CERASTES_BUILT_WITH_, LIBSTDCXX)(16);
int main() { return 0; }
