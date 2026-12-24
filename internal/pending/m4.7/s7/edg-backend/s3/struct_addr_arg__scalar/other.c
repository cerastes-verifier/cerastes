#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
struct wrap { int *p; };
void keep3(struct wrap *w) { kept = w->p; }
void where(void);
int main(void) { where(); where(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
