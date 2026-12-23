// probe d01_kc_c_param
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, inc};
static int take(unop const *const *t) { (void)t; return 0; }
int main(void) { (void)table; return take(NULL); }
