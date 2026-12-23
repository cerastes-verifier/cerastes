// probe d04_mid_const_drop_ret
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, inc};
static unop **drop(unop *const *t) { return t; }
int main(void) { (void)table; return drop(NULL) != NULL; }
