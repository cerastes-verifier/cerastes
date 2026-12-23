#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x);
static unop const table[2] = {f, f};
static int f(int x) { return table[x & 1](x); }
int main(void) { return f(1); }
