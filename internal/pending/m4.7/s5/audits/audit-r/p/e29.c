#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int (*unop)(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
extern unop gt[];
static int use(int x) CERASTES_REQUIRES(cerastes_reads(gt)) CERASTES_ENSURES(cerastes_reads(gt)) { return gt[5] != NULL ? x : 0; } // wrong: out of bounds
unop gt[2] = {inc, inc};
int main(void) { return use(1); }
