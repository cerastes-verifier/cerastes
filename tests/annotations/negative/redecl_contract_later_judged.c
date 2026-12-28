// expect: rejected cerastes-unsupported_expression @ L15
// expect: rejected cerastes-unsupported_expression @ L18
// expect: rejected cerastes-unsupported_expression @ L21
// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c23
// twin: tests/annotations/contracts/redecl_written_same.c
// Pins: record 0006 item 6 with question 2039: the later contract, which the front end takes for the first because its constants have the first's values, is kept and judged, and one that holds what cerastes does not judge is refused. Each second contract
// says `r == 1` or `r == 5` for gcc and clang and was verified with the first's value: a null arm under `sizeof` and under `__typeof__`, a `u8` string, and the same on a second declaration of a name for a function type, before and after the first use
// c-only: the arms of the `?:` are pointers that C++ does not take under `*`
#include <cerastes.h>
int g;

int under_sizeof(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int under_sizeof(int n) CERASTES_ENSURES(r, r == (int)sizeof(*(1 ? (void *)(0 && n) : (int *)0))) { return 4; }  // <- 1

int under_typeof(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int under_typeof(int n) CERASTES_ENSURES(r, r == (int)sizeof(__typeof__(*(1 ? (void *)(0 && n) : (int *)0)))) { return 4; }  // <- 2

int of_a_u8_string(int n) CERASTES_ENSURES(r, r == ((__typeof__(*"a"))-1 < 0 ? 4 : 5));
int of_a_u8_string(int n) CERASTES_ENSURES(r, r == ((__typeof__(*u8"a"))-1 < 0 ? 4 : 5)) { return 4; }  // <- 3

typedef int Named(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
typedef int Named(int n) CERASTES_ENSURES(r, r == (int)sizeof(*(1 ? (void *)(0 && g) : (int *)0)));  // <- 4
int through_a_name(int n) CERASTES_ENSURES(r, r == 4) { return 4; }

typedef int Later(int n) CERASTES_ENSURES(r, r == (int)sizeof(int));
int used_before(int n) CERASTES_ENSURES(r, r == 4) { return 4; }
int call_it(void) CERASTES_ENSURES(r, r == 4) { Later *p = used_before; return p(3); }
typedef int Later(int n) CERASTES_ENSURES(r, r == (int)sizeof(*(1 ? (void *)(0 && g) : (int *)0)));  // <- 5
