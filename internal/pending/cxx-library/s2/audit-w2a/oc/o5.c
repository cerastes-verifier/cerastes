#include <stdlib.h>
#include <string.h>
int *mk(void) { int *p = malloc(sizeof *p); if (p) { *p = 3; free(p); } return 0; }
int id(int x) [[cerastes::ensures(r, r == x)]] { return x; }
int main(void) { return id(0); }
