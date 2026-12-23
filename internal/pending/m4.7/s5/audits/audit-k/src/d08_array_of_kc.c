// probe d08_array_of_kc
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, inc};
int main(void) { unop const *a[1] = { table }; return a[0] != NULL; }
