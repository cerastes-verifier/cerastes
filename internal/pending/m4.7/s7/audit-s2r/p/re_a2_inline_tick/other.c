#include <stdio.h>
int count(void);
static int depth;
void tick(void) { if (depth++ == 0) count(); }
int main(void) { int v = count(); printf("count() = %d (the check says 3)\n", v); return v != 3; }
