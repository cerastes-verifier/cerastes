#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
template <class T> T *tm(void); extern template int *tm<int>(void);
int main(void) { kept = tm<int>(); tm<int>(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
