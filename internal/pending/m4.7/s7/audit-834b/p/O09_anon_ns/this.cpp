#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
namespace { constexpr int K = 4; }
[[cerastes::pure]] int f(int x) { const int &r = K; return x + r; }
int main() { return 0; }
