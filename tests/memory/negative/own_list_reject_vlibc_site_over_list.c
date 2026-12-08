// expect: rejected cerastes-unsupported_annotation @ L23
// expect: rejected cerastes-unsupported_annotation @ L24
// expect: rejected cerastes-unsupported_annotation @ L30
// expect: rejected cerastes-unsupported_annotation @ L31
// mode: c23
// c-only: cerastes_owns_vlibc_block is a vlibc atom the C++ front end rejects, so the C++ run would be refused earlier for another reason (record 0071 item 5; the M7 rule)
// twin: tests/memory/own_list_site_plain_over_list.c
// Pins: 0071 item 5 ('exactly this spelling', Audit C SF1, re-read SF-A; invariant 3): a plain `cerastes_owns_vlibc_block(s)` site over a list HOLDER (a struct with an owning field) and over a list NODE: a vlibc token cannot carry the list closure the site would draw (the reader accepted it with its list closure before the fix, against its own message): refused, `unsupported_annotation` at each clause (encode.cpp `list_site_pointer`'s vlibc test)
// Pre-registered: Audit C SF1 and the re-read's SF-A (probe s4.c L15, L16, L22, L23), before any run; four rejections: `unsupported_annotation` at the `requires` and the `ensures` clause of each function (C only; the plain-spelling twin is own_list_site_plain_over_list.c)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct stack {
  CERASTES_OWNING struct node *head;
};

void site_holder_vlibc(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_vlibc_block(s))  // <- here
    CERASTES_ENSURES(cerastes_owns_vlibc_block(s))  // <- here
{
  (void)s;
}

void site_node_vlibc(struct node *m)
    CERASTES_REQUIRES(cerastes_owns_vlibc_block(m))  // <- here
    CERASTES_ENSURES(cerastes_owns_vlibc_block(m))  // <- here
{
  (void)m;
}
