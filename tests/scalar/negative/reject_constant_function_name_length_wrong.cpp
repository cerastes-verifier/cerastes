// expect: rejected cerastes-unsupported_type @ L22
// expect: rejected cerastes-unsupported_declaration @ L26
// expect: rejected cerastes-unsupported_type @ L30
// expect: rejected cerastes-unsupported_type @ L34
// expect: rejected cerastes-unsupported_declaration @ L38
// expect: rejected cerastes-unsupported_type @ L38
// expect: rejected cerastes-unsupported_type @ L42
// expect: rejected cerastes-unsupported_expression @ L46
// expect: rejected cerastes-unsupported_type @ L46
// expect: rejected cerastes-unsupported_expression @ L50
// expect: rejected cerastes-unsupported_declaration @ L54
// expect: rejected cerastes-unsupported_type @ L58
// expect: rejected cerastes-unsupported_expression @ L62
// twin: tests/scalar/constant_written_forms.cpp
// Pins: record 0084 C3 (the array-type sentence, question 2011): the length of `__PRETTY_FUNCTION__` is the front end's spelling of the name (19 for `g1`); g++ 16 spells
// `long unsigned int g1()` (23), clang 21 as the front end (19): every form here gives an array type a count with no written bound
// Pre-registered from record 0084 (C1, C3, C6) and table T-W before half B's encoder exists
#include <cerastes.h>

unsigned long g2()
    CERASTES_ENSURES(r, r == 19)
{ return sizeof(decltype(__PRETTY_FUNCTION__)); }  // <- here

unsigned long g3()
    CERASTES_ENSURES(r, r == 19)
{ typedef __typeof__(__PRETTY_FUNCTION__) N; return sizeof(N); }  // <- here

unsigned long g4()
    CERASTES_ENSURES(r, r == 19)
{ [[maybe_unused]] auto& s = __PRETTY_FUNCTION__; return sizeof(s); }  // <- here

unsigned long g5()
    CERASTES_ENSURES(r, r == 19)
{ [[maybe_unused]] const __typeof__(__PRETTY_FUNCTION__)& q = __PRETTY_FUNCTION__; return sizeof(q); }  // <- here

unsigned long g6()
    CERASTES_ENSURES(r, r == 19)
{ const __typeof__(__PRETTY_FUNCTION__) s = "unsigned long g6()"; return sizeof s; }  // <- here

unsigned long g7()
    CERASTES_ENSURES(r, r == 19)
{ [[maybe_unused]] __typeof__(__PRETTY_FUNCTION__) *p = nullptr; return sizeof(*p); }  // <- here

unsigned long g8()
    CERASTES_ENSURES(r, r == 19)
{ [[maybe_unused]] char a[sizeof __PRETTY_FUNCTION__] = {}; return sizeof(a); }  // <- here

unsigned long g9()
    CERASTES_ENSURES(r, r == 19)
{ return sizeof(char[sizeof __PRETTY_FUNCTION__]); }  // <- here

unsigned long g10()
    CERASTES_ENSURES(r, r == 20)
{ enum { L = sizeof(__PRETTY_FUNCTION__) }; return L; }  // <- here

unsigned long g11()
    CERASTES_ENSURES(r, r == 20)
{ const int L = sizeof(__PRETTY_FUNCTION__); return L; }  // <- here

unsigned long g12()
    CERASTES_ENSURES(r, r == 20)
{ switch ((int)sizeof(char[sizeof __PRETTY_FUNCTION__])) { case 20: return 20; default: return 0; } }  // <- here
