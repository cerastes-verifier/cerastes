// probe d06_member_kc
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const table[2] = {inc, inc};
struct S { unop const *m; };
int main(void) { struct S s = { table }; return s.m != NULL; }
