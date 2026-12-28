// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L24
// twin: tests/scalar/sizeof_operand_types.cpp
// verify-options: --stdlib=libc++
// Pins: record 0084 C7 (i), (vi) and "The underlying type of an enumeration", question 2026: what is the C++ library's own is not on the list: a call through it under `decltype`, and the underlying type of an enumeration that no verified file declares, however it is reached. That of `std::memory_order` is `unsigned int` for the front end's libc++ and `int` for libstdc++, so that an overload is selected otherwise: the program verified with 2 and
// its g++ 16 and clang 21 binaries return 1 (libc++ agrees with the front end). Each claim is the front end's own, so only the refusal fails the test. Tied to libc++: with libstdc++ the type pass refuses L21, L23 and L24 first (`unsupported_type`), so the last gate is not reached there; each row alone is refused with both libraries
#include <atomic>
#include <cstdlib>
#include <type_traits>
#include <cerastes.h>

int pick(int) CERASTES_ENSURES(r, r == 1) { return 1; }
int pick(unsigned) CERASTES_ENSURES(r, r == 2) { return 2; }

unsigned long of_a_library_call(void) CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] decltype(std::abs(1)) x = 0; return sizeof x; }  // <- here
int of_the_builtin() CERASTES_ENSURES(r, r == 2) { __underlying_type(std::memory_order) x = 0; return pick(x); }  // <- here
int of_the_trait() CERASTES_ENSURES(r, r == 2) { std::underlying_type_t<std::memory_order> x = 0; return pick(x); }  // <- here
int of_an_alias() CERASTES_ENSURES(r, r == 2) { using order = __underlying_type(std::memory_order); order x = 0; return pick(x); }  // <- here
int of_a_cast() CERASTES_ENSURES(r, r == 2) { return pick(static_cast<std::underlying_type_t<std::memory_order>>(0)); }  // <- here
unsigned long of_its_size() CERASTES_ENSURES(r, r == 4) { return sizeof(std::underlying_type_t<std::memory_order>); }  // <- here
