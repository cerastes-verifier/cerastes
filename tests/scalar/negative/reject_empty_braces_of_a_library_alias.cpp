// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L14
// twin: tests/scalar/empty_braces_that_hide_no_type.cpp
// Pins: record 0084 C7 (v), the price: `std::size_t{}` is harmless (every compiler reads 0, as claimed) and is refused all the same, because the library names the type and no verified file does. The way out is `std::size_t(0)` (in the twin)
#include <cerastes.h>
#include <cstddef>
#include <string>

// refused though right: `iterator` here is the program's own structure, which every compiler reads alike; the library's alias of that name stands beside it (`<string>`), and the check asks a name, not what lookup finds. A declarator is accepted (`iterator i = {};`, in the twin)
struct iterator { int at; };

int of_a_library_typedef() CERASTES_ENSURES(r, r == 0) { return (int)std::size_t{}; }  // <- 1

int of_a_class_of_the_program_named_like_a_library_alias() CERASTES_ENSURES(r, r == 0) { iterator i = iterator{}; return i.at; }  // <- 2
