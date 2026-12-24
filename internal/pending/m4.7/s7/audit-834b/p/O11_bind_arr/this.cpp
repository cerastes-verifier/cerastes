#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { int t[2] = {x, 1}; auto [a, b] = t; return a + b; }
int main() { return 0; }
