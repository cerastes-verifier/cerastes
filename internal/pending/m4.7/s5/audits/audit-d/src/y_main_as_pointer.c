#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int call(int (*f)(void)) { return f == NULL; }
int main(void) { return call(main); }
