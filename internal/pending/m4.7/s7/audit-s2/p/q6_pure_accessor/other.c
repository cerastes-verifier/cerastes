#include <stdio.h>
int *peek(void);
void use(int *seen);
int *get(void) { return peek(); }
int main(void) { int v = 0; use(&v); printf("s = %d (the check says 3)\n", v); return v != 3; }
