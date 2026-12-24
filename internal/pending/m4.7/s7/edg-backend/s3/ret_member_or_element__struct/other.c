#include <stdio.h>
#include <stddef.h>
struct pair { int a; int b; };
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
int *where(void);
int main(void) { kept = where(); where(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
