#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { if (int y = x; y > 0) return y; else return -1; }
int main() { return 0; }
