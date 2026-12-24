#include <stdio.h>
struct st { unsigned char c; int k; };
struct st *where(void);
int use(void);
int *get_int(void) { void *p = where(); return p; }
int main(void) { printf("use() = %d\n", use()); return 0; }
