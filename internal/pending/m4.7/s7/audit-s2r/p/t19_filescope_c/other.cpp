#include <type_traits>
extern int *(*const hook)();
extern "C" int *get() { return hook(); }
