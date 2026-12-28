#include <cerastes.h>
int f(void) CERASTES_ENSURES(r, r == 2) { const int x = 1; __typeof__(__real__ x) y = 1; *(int *)&y = 2; return y; }
int main(void) { return f(); }
