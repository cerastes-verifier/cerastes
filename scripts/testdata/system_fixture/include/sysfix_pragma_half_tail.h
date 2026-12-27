// A system header (record 0075 item 10 (l): the fixture directory) that ends inside the argument
// of a macro that makes a pragma operator: what follows the `#include` in the program completes it. Clang and the front
// end take this shape, GCC refuses it.
#define SF_DO2(x) _Pragma(#x)
SF_DO2(GCC
