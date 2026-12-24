#include <stdio.h>
struct pair { int a; int b; };
struct box { int in[2]; };
struct pair *where(void);
int use(void);
struct box *get(void) { void *p = where(); return p; }
int main(void) { int v = use(); printf("use() = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
