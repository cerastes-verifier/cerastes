#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
struct wrap { int *p; };
void where(struct wrap *w);
int main(void) { struct wrap w = {0}; where(&w); kept = w.p; where(&w); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
