// expect: error null-dereference @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_locals_three_types.c
// Pins: 0074 item 16 (c) and item 18 (the operand rows of a `check` in a lemma body: a pointer local is dereferenced under its own row): the local `q` is initialised with the null constant and `*q` is read in a `check` under `q == NULL` (one error at the `check`; the twin reads `*q` under `q != NULL` with the permission its `requires` holds)
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error, category `null-dereference` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_LEMMA(void reads_null(int x)
    CERASTES_REQUIRES(0 <= x)
{
  int *q = NULL;
  if (q == NULL) {
    CERASTES_CHECK(*q == x);  // <- here
  }
})
