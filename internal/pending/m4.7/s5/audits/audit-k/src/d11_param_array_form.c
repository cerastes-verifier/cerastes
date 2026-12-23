// probe d11_param_array_form
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, inc};
static int rd(unop const t[2]) CERASTES_REQUIRES(cerastes_reads_range(t, 2)) CERASTES_ENSURES(cerastes_reads_range(t, 2)) { return t[0] != NULL ? t[0](1) : 0; }
int main(void) { return rd(table) == 2; }
