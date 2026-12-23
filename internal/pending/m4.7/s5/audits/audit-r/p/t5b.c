#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int f(int x);
static unop pick(void) CERASTES_ENSURES(r, r != NULL) { return f; }
static int f(int x) { unop p = pick(); return p(x); }
int main(void) { return f(1); }
