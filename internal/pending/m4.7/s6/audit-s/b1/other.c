#include <stdio.h>
struct A { int v; int x; };
struct B { int v; int y; };
struct A *where(void);
struct B *use(void);
struct B *get(void) { void *p = where(); return p; }
int main(void) { use(); int v = where()->v; printf("s.v = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
