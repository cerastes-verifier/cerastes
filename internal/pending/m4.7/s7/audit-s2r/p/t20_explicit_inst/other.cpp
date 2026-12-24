#include <type_traits>

extern "C" int *get() { static int x; return &x; }
