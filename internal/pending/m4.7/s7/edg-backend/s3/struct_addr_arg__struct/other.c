#include <stdio.h>
#include <stddef.h>
struct pair { int a; int b; };
static struct pair other;
static struct pair *kept;
struct pair *get(void) { return kept ? kept : &other; }
struct wrap { struct pair *p; };
void keep3(struct wrap *w) { kept = w->p; }
void where(void);
int main(void) { where(); where(); int v = kept->a; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
