
#include <type_traits>
int *peek(std::true_type);
extern "C" int *get() { return nullptr; }
