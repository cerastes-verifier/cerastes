#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { return x == INT_MAX ? x : x + 1; }
int main(void) { return 0; }
