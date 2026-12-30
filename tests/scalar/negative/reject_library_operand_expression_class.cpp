// expect: rejected cerastes-unsupported_expression @ L10
// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L12
// twin: tests/scalar/library_class_size_libcxx.cpp
// Pins: record 0083 item 7 (b) and (c), record 0084 C7: the size of a class of the library by its name is accepted, an operand whose expression has such a class as its type is not. The iterators of `std::vector` are the library's also where their class stands outside `std` (libstdc++'s `__gnu_cxx::__normal_iterator`).
#include <string>
#include <vector>
#include <cerastes.h>

int of_a_string(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(*(std::string*)0); }  // <- here
int of_an_iterator(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(*(std::vector<int>::iterator*)0); }  // <- here
int of_a_constant_iterator(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(*(std::vector<int>::const_iterator*)0); }  // <- here
