#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const ct[2] = {inc, NULL};
static unop *first(void) { return ct; } // `unop const *` as `unop *`
int main(void) { unop *w = first(); return w != NULL; }
