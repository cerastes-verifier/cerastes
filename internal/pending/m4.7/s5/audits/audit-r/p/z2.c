#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct reg { int n; unop tab[]; };
int use(struct reg *r) CERASTES_REQUIRES(cerastes_reads(*r)) CERASTES_ENSURES(cerastes_reads(*r)) { return r->tab[3] != NULL; } // wrong: no such element is known
int main(void) { return 0; }
