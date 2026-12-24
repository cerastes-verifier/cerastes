#include <stdio.h>
#include <stddef.h>
static int other;
static int *kept;
int *get(void) { return kept ? kept : &other; }
namespace n { extern int *(*hook)(void); }
int main(void) { kept = n::hook(); n::hook(); int v = *kept; printf("s = %d (the check says 3)\n", v); return v == 3 ? 0 : 1; }
