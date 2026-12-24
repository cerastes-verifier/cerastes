#include <type_traits>
int *peek();
extern "C" int *get() { return peek(); }
