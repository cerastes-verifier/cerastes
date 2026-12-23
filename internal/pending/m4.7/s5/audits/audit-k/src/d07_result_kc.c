// probe d07_result_kc
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, inc};
static unop const *get(void) { return table; }
int main(void) { return get() != NULL; }
