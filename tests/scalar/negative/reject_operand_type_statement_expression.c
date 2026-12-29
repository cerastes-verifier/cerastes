// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L23
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L25
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_expression @ L27
// expect: rejected cerastes-unsupported_expression @ L28
// c-only: a statement expression under `sizeof`, `__auto_type`, a C23 `auto`
// twin: tests/scalar/sizeof_operand_types_c.c
// Pins: record 0084 C7 (ix) (Audit T, B2): the block of a statement expression under `sizeof` declares nothing but variables written with an integer or floating type, and holds no statement with a block of its own; nobody evaluates it, so no reader judges
// what a declaration there deduces. The first two were verified with the front end's type (4), where the binaries of gcc 16 and clang 21 return 1
#include <cerastes.h>

enum color { red };

unsigned long of_an_auto_type(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(({ __auto_type t = (1 ? (void*)((void)0, 0) : p); *t; })); }  // <- here
unsigned long of_an_auto(int* p) CERASTES_ENSURES(r, r == 4) { return sizeof(({ auto t = (1 ? (void*)((void)0, 0) : p); *t; })); }  // <- here
unsigned long of_a_pointer(void) CERASTES_ENSURES(r, r == 4) { return sizeof(({ int* q = 0; (void)q; 1; })); }  // <- here
unsigned long of_an_atomic_variable(void) CERASTES_ENSURES(r, r == 4) { return sizeof(({ _Atomic int w = 0; (void)w; 1; })); }  // <- here
unsigned long of_a_typedef(void) CERASTES_ENSURES(r, r == 8) { return sizeof(({ typedef long T; (T)1; })); }  // <- here
unsigned long of_a_block_statement(void) CERASTES_ENSURES(r, r == 4) { return sizeof(({ if (1) { } 1; })); }  // <- here
unsigned long of_an_enumeration_variable(void) CERASTES_ENSURES(r, r == 4) { return sizeof(({ enum color c = red; (void)c; 1; })); }  // <- here
unsigned long of_a_static_pointer(void) CERASTES_ENSURES(r, r == 4) { return sizeof(({ static int* s; (void)s; 1; })); }  // <- here
unsigned long of_an_enumeration_result(void) CERASTES_ENSURES(r, r == 4) { return sizeof(({ int t = 0; (void)t; red; })); }  // <- here
int under_typeof(void) CERASTES_ENSURES(r, r == 0) { __typeof__(({ int t = 0; t; })) y = 0; return y; }  // <- here
