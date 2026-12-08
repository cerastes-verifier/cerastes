// expect: rejected cerastes-unsupported_annotation @ L24
// expect: rejected cerastes-unsupported_annotation @ L25
// expect: rejected cerastes-unsupported_annotation @ L26
// expect: rejected cerastes-unsupported_annotation @ L31
// expect: rejected cerastes-unsupported_annotation @ L32
// expect: rejected cerastes-unsupported_annotation @ L33
// mode: c23
// c-only: restrict does not exist in C++20 (EDG, clang++ and g++ refuse it, decision 0037 item 2)
// twin: tests/memory/own_list_borrow.c
// Pins: 0071 "Not built" (a marker or `restrict` on a parameter of a contract that holds a list, home M8; Audit D N4): `restrict` on a parameter of a function whose contract holds a list (a site `cerastes_owns_block(s)` of a stack, an instance `n == NULL || cerastes_owns_block(n)` of a node) is refused: six rejections: at each function's head record 0064 item 19's refusal of every `restrict` parameter (once per function), and at its `requires` and `ensures` clauses the refusal of the list's atom or instance in the contract of a function with a `restrict` pointer (record 0069 item 4; record 0071 items 4 and 5)
// Pre-registered from record 0071 and Audit D's probes p/f_restrict_site.c and f_restrict_instance.c (rejected), before any run in the suite; six rejections (first-run correction, question 160, run output in build/m4.5f4/s3/tm-run2.log: the same `restrict` cause also reaches each function's two clauses, as pred_reject_instance_restrict.c): `unsupported_annotation` at each function head and at its `requires` and `ensures` clauses
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void touch_site(struct stack *restrict s)  // <- here
    CERASTES_REQUIRES(cerastes_owns_block(s))
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  (void)s;
}

void touch_instance(struct node *restrict n)  // <- here
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  (void)n;
}
