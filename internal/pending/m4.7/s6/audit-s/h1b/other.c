#include <stdio.h>
struct point { int x; int y; };
struct point *where(void);
int use(void);
struct point *get(void) { struct point *o = where(); void *v = &o->y; return v; }
int main(void) { int v = use(); printf("use() = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
