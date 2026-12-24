#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
static const int T[3] = {1, 2, 3};
[[cerastes::pure]] int f(unsigned x) { return T[x % 3u]; }
int main(void) { return 0; }
