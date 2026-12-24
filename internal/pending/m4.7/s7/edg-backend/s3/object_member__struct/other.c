#include <stdio.h>
#include <stddef.h>
struct pair { int a; int b; };
static struct pair other;
static struct pair *kept;
struct pair *get(void) { return kept ? kept : &other; }
struct wrap { struct pair *p; };
void where(struct wrap *w);
int main(void) { struct wrap w = {0}; where(&w); kept = w.p; where(&w); int v = kept->a; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
