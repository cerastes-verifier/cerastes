#include <stdio.h>
#include <stdlib.h>
int *where(void);
static int *kept;
int *get(void) { return kept ? kept : calloc(1, sizeof(int)); }
int main(void) { kept = where(); printf("second\n"); fflush(stdout); where(); return 0; }
