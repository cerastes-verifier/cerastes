#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop *gp = (unop[2]){inc, NULL};
int main(void) { return gp[1](1); } // wrong: null
