#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { try { return x; } catch (int e) { return e; } }
int main() { return 0; }
