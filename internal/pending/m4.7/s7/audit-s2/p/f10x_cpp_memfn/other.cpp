#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
struct K { int *m(void); static int *t(void); };
int main(void) { kept = K::t(); K::t(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
