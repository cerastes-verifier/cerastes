#include <stdio.h>
int *where(int *p);
int main(void) { int *q = where(where(NULL)); printf("s = %d (the check says 3)\n", *q); return *q == 3 ? 0 : 1; }
