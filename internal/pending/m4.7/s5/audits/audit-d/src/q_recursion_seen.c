#include <cerastes.h>
#include <stddef.h>

int go(int (*f)(int), int x) CERASTES_REQUIRES(f != NULL);
int back(int x) { return go(back, x); }
int go(int (*f)(int), int x) { return f(x); }
int main(void) { return 0; }
