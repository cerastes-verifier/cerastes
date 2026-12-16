#include <cstring>
int f() { return (int)std::strlen("abc") + (int)__builtin_strlen("abc"); }
