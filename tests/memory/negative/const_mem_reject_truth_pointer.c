// expect: rejected cerastes-unsupported_annotation @ L18
// mode: c23, c++20
// twin: tests/memory/const_mem_contract_says.c
// Pins: the same for a `const` pointer member
// Pre-registered from record 0078 item 10, question 1549 and Audit M3; the failing line is the build's
#include <cerastes.h>
#include <stddef.h>
#include <stdbool.h>

struct node {
  int *const p;
  int v;
};

// Another unit defines it.
void touch(struct node *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a) && (bool)a->p == (bool)cerastes_old(a->p));

int ident(int a)
{
  return a;
}
