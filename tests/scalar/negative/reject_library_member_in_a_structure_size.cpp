// expect: rejected cerastes-unsupported_declaration @ L10
// expect: rejected cerastes-unsupported_declaration @ L11
// expect: rejected cerastes-unsupported_expression @ L13
// expect: rejected cerastes-unsupported_expression @ L14
// twin: tests/scalar/library_class_size_libcxx.cpp
// Pins: record 0083 item 7 (b): the size of a structure of the program that holds a class of the library, as a member or a base, is not accepted by the library class's rule: the member or the base is refused, and so is the size.
#include <string>
#include <cerastes.h>

struct Own { int k; std::string s; };  // <- here
struct Derived : std::string { };  // <- here

int with_a_member(void) CERASTES_ENSURES(r, r == 40) { return (int)sizeof(Own); }  // <- here
int with_a_base(void) CERASTES_ENSURES(r, r == 32) { return (int)sizeof(Derived); }  // <- here
