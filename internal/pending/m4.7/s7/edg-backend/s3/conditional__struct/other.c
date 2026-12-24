#include <stdio.h>
#include <stddef.h>
struct pair { int a; int b; };
static struct pair other;
static struct pair *kept;
struct pair *get(void) { return kept ? kept : &other; }
struct pair *where(int c);
int main(void) { kept = where(1); where(1); int v = kept->a; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
