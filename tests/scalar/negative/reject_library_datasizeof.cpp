// expect: rejected cerastes-unsupported_expression @ L7
// twin: tests/scalar/library_class_size_libcxx.cpp
// Pins: record 0083 item 7: `__datasizeof` of a class of the library stays refused: g++ has no such operator, so that no compiler of the list vouches for the number.
#include <string>
#include <cerastes.h>

int of_a_class(void) CERASTES_ENSURES(r, r == 32) { return (int)__datasizeof(std::string); }  // <- here
