#include <stdio.h>
int peek(int **out);
void use(int *seen);
int *get(void) { int *p; peek(&p); return p; }
int main(void) { int v = 0; use(&v); printf("s = %d (the check says 3)\n", v); return v != 3; }
