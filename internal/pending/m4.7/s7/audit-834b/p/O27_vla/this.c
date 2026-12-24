#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { int n = 3; int t[n]; t[0] = x; return t[0]; }
int main(void) { return 0; }
