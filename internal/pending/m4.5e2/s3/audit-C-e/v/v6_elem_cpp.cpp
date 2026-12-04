// audit C-e text: the C++ attribute spelling of an element atom; L3
#include <cerastes.h>
int f(int *p) [[cerastes::requires(cerastes::owns(p[1 << 1]))]] [[cerastes::ensures(r, cerastes::owns(p[1 << 1]))]] { return p[2]; }
