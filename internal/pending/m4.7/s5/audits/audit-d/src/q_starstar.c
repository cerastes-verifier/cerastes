#include <cerastes.h>
#include <stddef.h>

int call(int (*f)(int)) CERASTES_REQUIRES(f != NULL) { return (**f)(1); }
int main(void) { return 0; }
