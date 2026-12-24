#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
namespace N { constexpr int K = 4; }
[[cerastes::pure]] int f(int x) { const int *p = &N::K; const int &r = N::K; return x + *p + r; }
int main() { return 0; }
