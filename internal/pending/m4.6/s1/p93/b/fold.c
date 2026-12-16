#include <string.h>
int f(void) { return (int)strlen("abc") + (int)__builtin_strlen("abc"); }
