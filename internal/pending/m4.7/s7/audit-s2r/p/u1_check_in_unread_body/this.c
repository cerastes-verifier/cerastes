#include <cerastes.h>
[[cerastes::pure]] int f(int x) { CERASTES_CHECK(x == 0); return x; }
int main(void) { return 0; }
