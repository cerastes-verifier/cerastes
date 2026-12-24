// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 21 (the flip of `fnptr_kconst_reject_fn_type_param.c`): a function type with a `K *const *` parameter, the type plain, called with a `const` table
// Written at session 6 after Part T's code, before its first run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static unop const table[2] = {inc, dec};

typedef int (*reader)(unop const *t);

static int any([[maybe_unused]] unop const *t)
{
  return 1;
}

int use(reader f)
    CERASTES_REQUIRES(f != NULL)
{
  return f(table);
}

int main(void)
{
  return use(any) != 1 || table[0] != inc || table[1] != dec;
}
