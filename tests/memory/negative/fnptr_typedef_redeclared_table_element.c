// expect: rejected attr_redeclaration_mismatch @ L10
// mode: c23, c++20
// twin: tests/memory/fnptr_typedef_redeclared_equal.c
// Pins: record 0076 item 12, the amendment (rule 4): a function typedef repeated with a table parameter whose element type is once a contract type and once a plain one differs in a contract inside its type: EDG's #3607 at the later declarator. At the old pin the program verified with the first declaration's contract silently deciding
// Pre-registered from record 0076 (the amendment) before the code; the c++20 run was not probed
#include <cerastes.h>

typedef int step_fn(int x) CERASTES_REQUIRES(x > 0) CERASTES_ENSURES(r, r == x);
typedef int walk_fn(step_fn **t, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(t, n));
typedef int walk_fn(int (**t)(int), int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(t, n));

int f(void)
{
  return 0;
}
