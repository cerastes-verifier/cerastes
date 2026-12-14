// expect: rejected cerastes-ghost @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_dbl_twice.c
// Pins: 0074 item 16 (d): a pointer argument of a lemma call that is a member read (`n->next`): a pointer argument is a pointer variable or the null constant (item 16 (d); the edg-backend's probe `pr/q26`)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one rejection `cerastes-ghost` at the marked line (a pointer argument of a lemma call that is a member read (`n->next`): a pointer argument is a pointer variable or the null constant (item 16 (d); the edg-backend's probe `pr/q26`)). UNSURE: the tag and the line (the ghost statement's, the argument's: one line). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

struct node {
  struct node *next;
  int v;
};

CERASTES_LEMMA(void lem(struct node *n) { })

void use([[maybe_unused]] struct node *n)
{
  CERASTES_GHOST(lem(n->next));  // <- here
}
