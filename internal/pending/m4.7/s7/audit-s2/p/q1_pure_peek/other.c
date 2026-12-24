#include <stdio.h>
int *peek(void);
int use(void);
int *get(void) { return peek(); }
int main(void) { int v = use(); printf("*p = %d (the check says 3)\n", v); return v != 3; }
