#include <type_traits>
bool peek(int **);
extern "C" int *get() { int *o; peek(&o); return o; }
