#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
[[cerastes::pure]] int f(int x) { if (x) goto L; return 1; L: return 0; }
int main(void) { return 0; }
