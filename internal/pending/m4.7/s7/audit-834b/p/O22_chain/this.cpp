#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int g(int x, int y = 2) { return x + y; }
[[cerastes::pure]] int f(int x) { return g(x) + g(x, 1); }
int main() { return 0; }
