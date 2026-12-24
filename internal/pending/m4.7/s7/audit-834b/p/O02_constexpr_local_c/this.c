#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { constexpr int K = 3; return x + K; }
int main(void) { return 0; }
