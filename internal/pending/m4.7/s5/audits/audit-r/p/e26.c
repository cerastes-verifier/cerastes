#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
extern unop const t[];
static int use(int x) { return t[5](x); } // wrong: out of bounds
unop const t[2] = {inc, inc};
int main(void) { return use(1); }
