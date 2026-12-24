#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { const char *s = "abc"; return x + s[1] + "de"[0]; }
int main() { return 0; }
