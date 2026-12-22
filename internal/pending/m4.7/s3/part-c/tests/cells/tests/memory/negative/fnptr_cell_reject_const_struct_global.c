// expect: rejected cerastes-unsupported_declaration @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_struct.c
// Pins: record 0076 Not built (S15): a `const` structure global that holds a function pointer
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*cb)(int);
  int k;
};

static const struct ops table = {inc, 0};  // <- here

int main(void)
{
  return table.cb(1) + table.k;
}
