#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
struct S { int a; int b; };
[[cerastes::pure]] int f(const S &s) { const auto &[a, b] = s; return a + b; }
int main() { return 0; }
