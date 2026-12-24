#include <stdio.h>
struct pair { int a; int b; };
struct pair *where(void);
static struct pair *kept; static struct pair first;
struct pair *get(void) { return kept ? kept : &first; }
int main(void) { kept = where(); struct pair *q = where(); printf("s.a = %d (the check says 3)\n", q->a); return q->a == 3 ? 0 : 1; }
