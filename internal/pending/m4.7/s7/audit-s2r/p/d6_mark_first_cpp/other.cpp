#include <type_traits>
extern "C" int *peek();
extern "C" int *get() { return peek(); }
