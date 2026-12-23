// probe d03_kc_local_pp
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, inc};
int main(void) { unop const *p = table; unop const *const *pp = &p; return pp != NULL; }
