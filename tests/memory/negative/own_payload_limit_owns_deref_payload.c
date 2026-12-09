// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/own_payload_int.c
// Pins: 0073 listed limits (session 3; home M8; Re-read P issue 1; fails closed): `cerastes_owns(*e->val)`, a DEREFERENCE of a payload pointer, in a `requires` is not refused at its line (the contract refusal checks the member place and a place reached through it, not the `*P` spelling) but fails closed in Silicon: `permission` at the contract line ("the contract of `f1` reads `e->val` without owning it"). Pinned as it behaves; the payload is held by its node's predicate, no atom names it (own_payload_reject_owns_member.c is the direct member, refused)
// Pre-registered from record 0073 listed limits and Re-read P issue 1 (the auditor's probe s/s1_contract_escapes.c, f1: `permission` at the contract line, both modes), one error at the `requires`, before any run
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct entry {
  CERASTES_OWNING struct entry *next;
  CERASTES_OWNING struct record *rec;
  CERASTES_OWNING int *val;
  int key;
};

void f1(struct entry *e)
    CERASTES_REQUIRES(e != NULL && cerastes_owns(*e->val))  // <- here
{
  (void)e;
}
