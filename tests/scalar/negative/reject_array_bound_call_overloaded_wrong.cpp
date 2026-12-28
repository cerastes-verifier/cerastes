// expect: rejected cerastes-side_effect_not_evaluated @ L14
// expect: rejected cerastes-unsupported_type @ L14
// expect: rejected cerastes-side_effect_not_evaluated @ L15
// expect: rejected cerastes-unsupported_type @ L15
// twin: tests/scalar/array_bound_sizeof_call.cpp
// Pins: record 0084 C4, Audit B (B1): in an array's size a call of an overloaded function is refused, whatever its arguments: compilers can pick another overload than the front end, and nothing runs the call. The second was verified with 4 where g++ 16
// returns 1
#include <cerastes.h>
int which(int);
long long which(long);
char g(int* p, int k);
int g(unsigned short p, long k);

unsigned long of_plain_arguments() CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] char b[sizeof(which(0))] = {}; return sizeof(b); }  // <- here
unsigned long of_a_cast_of_zero() CERASTES_ENSURES(r, r == 4) { [[maybe_unused]] char b[sizeof(g((long)0, 1))] = {}; return sizeof(b); }  // <- here
