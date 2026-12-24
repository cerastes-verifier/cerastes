#include <stdio.h>
static int n = 0;
static void exit(int x) { n = x; }
int main(void) { exit(3); printf("after %d\n", n); return n == 3 ? 0 : 1; }
