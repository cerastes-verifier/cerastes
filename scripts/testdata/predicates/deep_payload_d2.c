// Source of deep_payload_d2.vpr(+.map) in this directory, a lint fixture of DeepFoldTests (record 0073 item 17).
// Produced by: cerastes verify deep_payload_d2.c --std=c23 --keep-vpr (the S13 build with Part F and audit F's B1, no Silicon: --cerastes_verify_selftest=silicon_timeout); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under this name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>
struct record { int id; };
struct entry { CERASTES_OWNING struct entry *next; CERASTES_OWNING struct record *rec; };
struct shelf { CERASTES_OWNING struct entry *entries; };
void take(struct shelf *s, struct record *r)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(r))
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(r))
{
}
void fresh(struct shelf *s, struct record *x)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(x) && s->entries != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(x))
{
  struct entry *h = s->entries;
  struct entry *m = h->next;
  if (m == NULL) { abort(); }
  struct record *r = m->rec;
  if (r == NULL) { abort(); }
  r->id = 1;
  take(s, x);
}
