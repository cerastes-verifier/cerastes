#include <stdio.h>
struct pair { int a; int b; };
struct box { int in; };
struct pair *where(void);
int use(void);
struct box *get(void) { struct pair *o = where(); void *v = &o->b; return v; }
int main(void) { printf("a != b is %d (the check says 1)\n", use()); return 0; }
