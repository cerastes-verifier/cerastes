#include <stdio.h>
#include <stddef.h>
struct pair { int a; int b; };
static struct pair other;
static struct pair *kept;
struct pair *get(void) { return kept ? kept : &other; }
typedef void sink_t(struct pair *p);
static void keep(struct pair *p) { kept = p; }
void where(sink_t *k);
int main(void) { where(keep); where(keep); int v = kept->a; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
