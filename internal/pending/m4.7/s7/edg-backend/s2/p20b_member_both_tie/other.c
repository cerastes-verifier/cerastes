#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
int *where(void);
struct wrap { int *p; }; void use(struct wrap *o);
void refill(struct wrap *o) { free(o->p); o->p = where(); }
int main(void) { struct wrap w = {malloc(sizeof(int))}; use(&w); int v = *where(); printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
