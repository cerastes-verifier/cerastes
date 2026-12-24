#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { return x + __func__[0]; }
int main(void) { return 0; }
