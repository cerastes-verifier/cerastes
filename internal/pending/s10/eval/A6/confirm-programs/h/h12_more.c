#include <cerastes.h>
static int hidden(int i);
static int (*const table[1])(int) = {hidden};
static int hidden(int i) { int a[1] = {0}; int j = i < 0 ? 5 : 5; return a[j]; }
int main(void) { return 0; }
