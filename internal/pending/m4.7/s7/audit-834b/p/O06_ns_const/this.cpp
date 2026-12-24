#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
namespace N { constexpr int K = 4; const int L = 5; namespace M { inline constexpr long Z = 9; } }
[[cerastes::pure]] int f(int x) { return x + N::K + N::L + (int)N::M::Z; }
int main() { return 0; }
