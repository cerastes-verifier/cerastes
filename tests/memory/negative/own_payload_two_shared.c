// expect: error permission @ L39
// mode: c23, c++20
// twin: tests/memory/own_payload_two.c
// Pins: 0073 item 8 (the sibling row between payloads of one pointee type; S59 (p) twin s59_p_two_payloads_shared_fail.vpr: the payload sibling row alone, and without it Viper's own `fold` fails): `e->b` is the same record as `e->a`: the fold on demand at the `return` fails the sibling row: one `permission` at the `return` (text: the two payloads `e->a` and `e->b` point to the same block)
// Pre-registered from record 0073 item 8 and S59 (p), one error at the `return` (UNSURE: the category is `permission` as the links' sibling row; that the second store of `ra` reports nothing earlier), before any run
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct entry2 {
  CERASTES_OWNING struct entry2 *next;
  CERASTES_OWNING struct record *a;
  CERASTES_OWNING struct record *b;
  int key;
};

struct entry2 *entry2_push(struct entry2 *rest, int key)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct entry2 *e = (struct entry2 *)malloc(sizeof(struct entry2));
  if (e == NULL) {
    abort();
  }
  struct record *ra = (struct record *)malloc(sizeof(struct record));
  if (ra == NULL) {
    abort();
  }
  ra->id = 1;
  ra->score = 2;
  e->next = rest;
  e->a = ra;
  e->b = ra;
  e->key = key;
  return e;  // <- here
}
