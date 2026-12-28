#include <stdlib.h>
#include <cerastes.h>
struct s { int vlibc_abs; };
int f(void) { struct s x = {1}; return x.vlibc_abs; }
