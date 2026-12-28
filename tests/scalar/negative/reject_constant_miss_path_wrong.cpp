// expect: rejected cerastes-unsupported_type @ L13
// expect: rejected cerastes-unsupported_declaration @ L14
// expect: rejected cerastes-unsupported_expression @ L14
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 D3 (iv) and "Not built": forms without a mark, by choice, correct programs that stay refused: a template argument `2 + 1` outside a template, a list in parentheses,
// (the operand of a user-defined literal and a class-valued default argument have no program: a literal operator of the program and a struct default argument are refused by themselves)
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <array>
#include <cerastes.h>

struct P { int a; int b; };

int m1(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::array<char, 2 + 1>*); }  // <- here
int m2(void) CERASTES_ENSURES(r, r == 1) { constexpr P p(1, 2); return p.a; }  // <- here
