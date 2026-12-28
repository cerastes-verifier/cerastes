// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L28
// expect: frontend-warning alignof_incomplete_type @ L24
// c-only: `_Atomic(T)`, GNU `__alignof__` and `sizeof` of a function type and of `void`
// twin: tests/scalar/sizeof_operand_types_c.c
// Pins: record 0084 C7 "`_Alignof` of an expression" (the comparison of this session and Audit T, B4): `__alignof__` of a function type is 1 for the front end and gcc and 4 for clang, an `_Atomic` structure of three bytes is padded to four by clang and the front
// end and not by gcc; `void` and a function type are never on the list, under `sizeof` either. Each claim is the front end's own, so only the refusal fails the test
#include <cerastes.h>

struct three { char a[3]; };
typedef int Fn(int);
typedef _Atomic(struct three) Padded;
int g(void) CERASTES_ENSURES(r, r == 0) { return 0; }

unsigned long alignment_of_a_function_type(void) CERASTES_ENSURES(r, r == 1) { return __alignof__(int(void)); }  // <- here
unsigned long alignment_of_a_typedef_of_one(void) CERASTES_ENSURES(r, r == 1) { return __alignof__(Fn); }  // <- here
unsigned long alignment_of_a_typeof_of_one(void) CERASTES_ENSURES(r, r == 1) { return __alignof__(__typeof__(g)); }  // <- here
unsigned long alignment_of_void(void) CERASTES_ENSURES(r, r == 1) { return __alignof__(void); }  // <- here
unsigned long size_of_a_function_type(void) CERASTES_ENSURES(r, r == 1) { return sizeof(Fn); }  // <- here
unsigned long size_of_an_atomic_structure(void) CERASTES_ENSURES(r, r == 4) { return sizeof(_Atomic(struct three)); }  // <- here
unsigned long alignment_of_an_atomic_structure(void) CERASTES_ENSURES(r, r == 4) { return _Alignof(_Atomic(struct three)); }  // <- here
unsigned long size_of_a_typedef_of_one(void) CERASTES_ENSURES(r, r == 4) { return sizeof(Padded); }  // <- here
