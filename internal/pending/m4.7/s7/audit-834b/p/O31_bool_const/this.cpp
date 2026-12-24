#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
inline constexpr bool B = true; extern const long EL; const long EL = 5;
[[cerastes::pure]] int f(int x) { return B ? x : (int)EL; }
int main() { return 0; }
