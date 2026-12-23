#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const ct[2] = {inc, NULL};
static unop *local(void) { static unop const st[2] = {inc, NULL}; return st; }
int main(void) { unop *w = local(); return w != NULL; }
