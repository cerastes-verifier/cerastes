// expect: rejected cerastes-unsupported_type @ L14
// expect: rejected cerastes-unsupported_type @ L15
// expect: rejected cerastes-unsupported_type @ L16
// expect: rejected cerastes-unsupported_type @ L17
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 C3 (no template argument is accepted by the field): a type named twice with two spellings of one argument, the literal naming included, a selected `int{}` and a computed condition. Templates are refused today (M5), so it is the type's gate that reports: the test notices when a session accepts templates
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <array>
#include <string>
#include <string_view>
#include <cerastes.h>

// one instance, the first naming's constant: what the second wrote is nowhere in the IL
int t1(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::array<char, 5>*); }  // <- here
int t2(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::array<char, (int)sizeof(std::string) - 19>*); }  // <- here
int t3(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::array<char, (sizeof(long) == 8) ? int{} : 1>*); }  // <- here
int t4(void) CERASTES_ENSURES(r, r == 8) { return (int)sizeof(std::array<char, (1 == (int)std::string_view("c").compare("a") ? 2 : 1)>*); }  // <- here
