#include <cerastes.h>
# 1 "/usr/include/stdio.h" 1 3 4
#pragma weak pub = count
# 5 "marker.c" 2
static int count(int a) { return a; }
int main(void) { return count(0); }
