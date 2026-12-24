// expect: error null-dereference @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_fn_type_param.c
// Pins: record 0076 item 21: the pointer of a type with a table parameter is still checked for null at the call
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
{
  return f(table);  // <- here
}

int main(void)
{
  return use(any) != 1 || table[0] != inc || table[1] != dec;
}
