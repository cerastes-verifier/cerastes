#include <stdio.h>
struct A { int v; };
struct A *where(void);
int api(struct A *a);
int main(void) { int v = api(where()); printf("api(where()) = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
