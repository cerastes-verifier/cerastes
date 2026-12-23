#include <cerastes.h>
#include <stdlib.h>

int call(int (*f)(int)) CERASTES_REQUIRES(f != NULL) { return f(4); }
int main(void) { return call(abs); }
