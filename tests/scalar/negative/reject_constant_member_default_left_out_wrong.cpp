// expect: rejected cerastes-unsupported_declaration @ L8
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 M2 and C1 (c), (e): a member that a list leaves out and that has its own initializer is no "zero of the front end's own". A struct with a default member initializer is refused today (M7), so that refusal reports: the test notices when a session accepts the initializers
// `compare` is 2 in the front end's library and 1 in the binary of g++ 16, so `b` is 0 here and -1 there
#include <string_view>
#include <cerastes.h>

struct S { int a; int b = std::string_view("c").compare("a") - 2; };  // <- here
int of_a_local() CERASTES_ENSURES(r, r == 0) { S s {5}; return s.b; }
