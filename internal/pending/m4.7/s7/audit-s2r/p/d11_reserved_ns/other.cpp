#include <type_traits>
namespace cerastes { int *peek(); }
extern "C" int *get() { return cerastes::peek(); }
