#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { return x + __func__[0]; }
int main() { return 0; }
