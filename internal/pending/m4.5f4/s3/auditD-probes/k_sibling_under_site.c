// expect: rejected cerastes-unsupported_annotation @ L20
// mode: c23, c++20
// twin: tests/memory/own_list_push.c
// Pins: 0071 item 4 (Audit A's SF3, home M4.8): a non-list owning sibling beside a list leaf (`owning struct node *list; owning int *x;`) under an unwritten `cerastes_owns_block` site: refused at the atom, naming M4.8 (the whole-object merge), not by a backstop's `unsupported_expression`
// Pre-registered from Audit A (build/m4.5f4/s1/auditor-report-A-1.md) and the fixes' reports (il-analyst report 7, edg-backend report 9), before any run on the fixed build; one rejection at the `requires` atom (edg-backend report 9, probe s3.c: `unsupported_annotation` at its L6)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct s2 {
  CERASTES_OWNING struct node *list;
  CERASTES_OWNING int *x;
};

void f(struct s2 *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))  // <- here
{
  (void)s;
}
