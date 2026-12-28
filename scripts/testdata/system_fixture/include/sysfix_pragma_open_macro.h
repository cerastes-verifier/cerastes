// A system header (record 0075 item 10 (l): the fixture directory) that ends inside the argument list of the macro that
// makes the operand of its pragma operator: what follows the `#include` in the program completes it.  Clang and the front
// end take this shape, GCC refuses it.
#define SF_QUOTE(x) #x
_Pragma(SF_QUOTE(
