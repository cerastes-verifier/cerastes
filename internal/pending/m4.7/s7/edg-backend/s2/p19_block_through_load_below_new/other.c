#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
struct wrap { int *p; }; struct wrap *use(void);
struct wrap *get(void) { struct wrap *w = malloc(sizeof *w); w->p = where(); return w; }
int main(void) { use(); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
