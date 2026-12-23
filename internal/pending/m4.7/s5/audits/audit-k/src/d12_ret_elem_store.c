// probe d12_ret_elem_store
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, inc};
static void set(unop **pp, unop *v) CERASTES_REQUIRES(cerastes_owns(*pp)) CERASTES_ENSURES(cerastes_owns(*pp)) { *pp = v; }
int main(void) { unop m[2] = {inc, inc}; unop *q = m; unop const *p = table; set(&q, p); q[0] = NULL; return 0; }
