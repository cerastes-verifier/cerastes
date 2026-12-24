#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { int s = 0; for (int i = 0; i < 3; i = i + 1) { int k = i; s = s + k; } return s + x; }
int main(void) { return 0; }
