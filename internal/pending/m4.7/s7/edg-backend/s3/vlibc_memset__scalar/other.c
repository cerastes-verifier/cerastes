#include <stdio.h>
#include <stddef.h>
static char other;
static char *kept;
char *get(void) { return kept ? kept : &other; }
char *where(void);
int main(void) { kept = where(); where(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
