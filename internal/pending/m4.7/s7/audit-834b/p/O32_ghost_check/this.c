#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { CERASTES_CHECK(x == x); return x; }
int main(void) { return 0; }
