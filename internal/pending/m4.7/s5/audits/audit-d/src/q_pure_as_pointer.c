#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int half(int x) { return x / 2; }
int call(int (*f)(int)) CERASTES_REQUIRES(f != NULL) { return f(4); }
int main(void) { return call(half); }
