#include <cerastes.h>
int f() { const int *p = (const int[]){1, 2, 3}; return p[0]; }
