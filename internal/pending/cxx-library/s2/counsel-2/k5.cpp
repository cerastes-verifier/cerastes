#include <stdlib.h>
int f(int* p) [[cerastes::requires(cerastes_owns(*p))]] { return *p; }
int main() { int x = 1; return f(&x); }
