#include <type_traits>
extern int *(*const *const hook)();
extern "C" int *get() { return (*hook)(); }
