#include <cerastes.h>
#include <array>
using A5 = std::array<char, 5>;
int f() CERASTES_ENSURES(r, r == 1) { return 1; }
int main() { return 0; }
