#include <type_traits>
int *peek(void);
extern "C" int *get() { return peek(); }
