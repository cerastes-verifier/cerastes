// expect: rejected cerastes-ghost @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (f): a lemma whose contract holds the list instance cerastes writes for an owning-field node (`n == NULL || cerastes_owns_block(n)` over a struct with a `CERASTES_OWNING` member; record 0073; item 16 (f): M8)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a lemma whose contract holds the list instance cerastes writes for an owning-field node (`n == NULL || cerastes_owns_block(n)` over a struct with a `CERASTES_OWNING` member; record 0073; item 16 (f): M8)). UNSURE: the line: the lemma's declarator line, or the clause's (the edg-backend's R11: "at the lemma (contract)"); the user-written predicates `nodes(n)` and `cell(c)` of the positives are NOT this form (their predicates are the user's). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

CERASTES_LEMMA(void keep_list(struct node *n)  // <- here
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
})

int keep(int x)
{
  return x;
}
