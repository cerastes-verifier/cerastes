#include <stdio.h>
#include <stdlib.h>
extern "C" int *where(int **addr, int *seen);
static int *kept;
extern "C" int *get(void) { return kept ? kept : (int *)calloc(1, sizeof(int)); }
int main(void) { int seen = 0; free(where(&kept, &seen)); where(&kept, &seen); printf("s = %d (the check says 3)\n", seen); return seen != 3; }
