#include <cerastes.h>
#include <stdlib.h>
void f() { int *p = (int *)vlibc_malloc(sizeof(int)); vlibc_free(p); }
