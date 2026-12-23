#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
extern unop const t[];
static int use(int x) { return t[1](x); }
unop const t[2] = {inc, NULL};
int main(void) { return use(1); } // wrong: t[1] is null
