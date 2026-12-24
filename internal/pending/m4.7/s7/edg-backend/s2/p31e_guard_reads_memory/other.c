#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
void use(void);
void get(int *p, int *f) { *f = 1; }
int main(void) { use(); return 0; }
