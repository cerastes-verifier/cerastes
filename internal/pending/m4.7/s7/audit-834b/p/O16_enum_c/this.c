#include <cerastes.h>
#include <stddef.h>
#include <limits.h>
enum F { b = 4 };
[[cerastes::pure]] int f(int x) { enum { c = 5 }; return x + b + c; }
int main(void) { return 0; }
