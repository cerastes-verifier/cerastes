#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(register int x) { register int y = x; return y; }
int main(void) { return 0; }
