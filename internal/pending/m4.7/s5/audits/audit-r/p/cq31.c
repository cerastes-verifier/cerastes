#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
static unop const ct[2] = {inc, NULL};
static unop *second(void) { return &ct[1]; }
int main(void) { unop *w = second(); return w != NULL; }
