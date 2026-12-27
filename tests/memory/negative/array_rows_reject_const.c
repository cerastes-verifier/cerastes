// expect: error lifetime @ L16
// expect: error null-dereference @ L16
// expect: error lifetime @ L21
// expect: error null-dereference @ L21
// expect: error lifetime @ L26
// expect: error null-dereference @ L26
// mode: c23, c++20
// twin: tests/memory/array_rows_spellings.c
// Pins: record 0078 items 3 and 7 (S15, question 1535): a `const` row parameter is accepted in each spelling, `const int a[][3]`, `const int (*a)[3]` and `const row *a`; with no contract each read is refused as any pointer parameter's is
#include <cerastes.h>

typedef int row[3];

int plain(const int a[][3])  // <- here
{
  return a[0][0] * 0;
}

int star(const int (*a)[3])  // <- here
{
  return a[0][0] * 0;
}

int typedefed(const row *a)  // <- here
{
  return a[0][0] * 0;
}
