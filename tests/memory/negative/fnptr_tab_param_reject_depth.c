// expect: rejected cerastes-unsupported_type @ L17
// expect: rejected cerastes-unsupported_type @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_param.c
// Pins: record 0076 item 21 and "Not built" (M8): a function type whose parameter is itself a function pointer, or a pointer to a pointer to a table, has no signature a contract can use
// Written at session 6 after Part T's code; the program or its expectation was corrected after its first run (question 160)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

typedef void one_fn(unop_fn *t);

typedef void three_fn(unop_fn ***t);

void use_one(one_fn *f)  // <- here
    CERASTES_REQUIRES(f != NULL);

void use_three(three_fn *f)  // <- here
    CERASTES_REQUIRES(f != NULL);
