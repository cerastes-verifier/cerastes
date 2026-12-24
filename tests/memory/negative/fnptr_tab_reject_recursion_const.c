// expect: rejected cerastes-function_pointer_recursion @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_param.c
// Pins: record 0076 items 7, 8 and 21: a call through a pointer whose type grants a `const` table that holds the caller: a cycle by what the contract grants
// Written at session 6 after Part T's code, before its first run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

typedef int look_fn(unop_fn *const *t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1))
    CERASTES_ENSURES(cerastes_reads_range(t, 1));

static look_fn *chosen;

void keep(look_fn *p)
    CERASTES_REQUIRES(cerastes_owns(chosen))
    CERASTES_ENSURES(cerastes_owns(chosen))
{
  chosen = p;
}

int again(int x);

static unop_fn *const table[1] = {again};  // <- here

int again([[maybe_unused]] int x)
    CERASTES_REQUIRES(cerastes_reads(chosen))
    CERASTES_ENSURES(cerastes_reads(chosen))
{
  look_fn *v = chosen;
  return v != NULL ? v(table) : 0;
}
