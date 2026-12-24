#include <stdio.h>
#include <stddef.h>
struct pair { int a; int b; };
static struct pair other;
static struct pair *kept;
struct pair *get(void) { return kept ? kept : &other; }
void where(struct pair **out);
int main(void) { where(&kept); struct pair *k = kept; where(&k); int v = kept->a; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
