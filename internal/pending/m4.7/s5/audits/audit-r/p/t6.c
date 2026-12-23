#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
unop get(void) CERASTES_ENSURES(r, r != NULL);
int f(int x) { unop p = get(); return p(x); }
unop keep = f;
int main(void) { return 0; }
