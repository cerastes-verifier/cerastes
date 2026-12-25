// Source of deep_payload_d1.vpr(+.map) in this directory, a lint fixture of DeepFoldTests (record 0073 item 17, (C2) for payloads at a depth of one, question 1208).
// Produced by: cerastes verify deep_payload_d1.c --std=c23 --keep-vpr (the S14 build with Commit Q, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; CERASTES_OWNING int *tag; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void take(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r))
{
}
void one(struct shelf *s, struct record *x)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(x) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(x))
{
  struct entry *h = s->entries;
  struct record *r = h->rec;
  if (r == NULL) { abort(); }
  r->id = 1;
  take(s, x);
}
struct record *first(struct shelf *s, struct record *x)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(x) && s->entries != NULL)
    CERASTES_ENSURES(q, cerastes_owns_block(s) && cerastes_owns_block(q))
{
  struct entry *h = s->entries;
  struct record *r = h->rec;
  if (r == NULL) { abort(); }
  r->id = 2;
  return x;
}
