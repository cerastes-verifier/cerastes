#include <stdio.h>
int *peek(int *seen);
int use(int *seen);
static int *kept;
static int other;
int *get(void) { return kept ? kept : &other; }
int main(void) { int v = 0; kept = peek(&v); use(&v); printf("s = %d (the check says 3)\n", v); return v != 3; }
