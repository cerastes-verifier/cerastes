#include <stdio.h>
struct pair { int a; int b; };
struct box { int k; struct { int in; } w; };
struct pair *where(void);
int use(void);
struct box *get(void) { struct pair *o = where(); void *v = o; return v; }
int main(void) { int v = use(); printf("use() = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
