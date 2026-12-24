#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
static const int K = 7;
const int L = 8;
constexpr int M = 9;
[[cerastes::pure]] int f(int x) { const int *p = &K; return x + *p + L + M; }
int main(void) { return 0; }
