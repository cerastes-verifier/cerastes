// expect: rejected cerastes-unsupported_expression @ L11
// expect: rejected cerastes-unsupported_expression @ L12
// expect: rejected cerastes-unsupported_expression @ L13
// expect: frontend-warning set_but_not_used @ L12
// c-only: C++'s `__typeof__` keeps a type's qualifiers as `decltype` does
// twin: tests/scalar/sizeof_operand_types_c.c
// Pins: record 0084 C7, question 2026: `__typeof__` of an lvalue that is not a plain name keeps its `const` for gcc 16 and clang 21 and drops it for the front end, so the object is `const` in the binary and written
// through a cast it is undefined behaviour there; refused where the operand's type is qualified and the typeref's is not. `typeof_unqual`, which drops them rightly, cannot be told from it and is refused with it (stated in record 0084 C7). The claim is the front end's own
#include <cerastes.h>

int of_a_dereference(void) CERASTES_ENSURES(r, r == 2) { const int k = 1; __typeof__(*&k) x = 1; *(int*)&x = 2; return x; }  // <- here
int of_an_element(void) CERASTES_ENSURES(r, r == 2) { const int ca[1] = {1}; __typeof__(ca[0]) x = 1; *(int*)&x = 2; return x; }  // <- here
int of_an_unqualified_copy(void) CERASTES_ENSURES(r, r == 1) { const int k = 1; typeof_unqual(k) x = 1; return x + k - k; }  // <- here
