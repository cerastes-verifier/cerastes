#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
extern unop gt[];
int use(void) CERASTES_REQUIRES(cerastes_reads(gt)) CERASTES_ENSURES(cerastes_reads(gt)) { return gt[5] != NULL; } // wrong: the length is not known
int main(void) { return 0; }
