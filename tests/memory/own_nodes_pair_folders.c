// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 item 6 (the pair row between instances of node predicates, of one predicate or of two): `folders_pass_on` passes two distinct non-null folders (and swapped) to a callee that needs both; `both_empty` passes two empty folders and a null folder with a null item (two instances of two predicates): the row is `a == null || a != b`, so empty instances pass (record 0071's listed false alarm is lifted for mutual predicates); an instance of the folder predicate and one of the item predicate are two predicates (no shared pointer is possible between the types: the row is redundant there and has no C twin)
// Pre-registered from record 0073 items 6 and S59 (n) (two instances of two predicates in one clause list verify), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct item;

struct folder {
  CERASTES_OWNING struct item *items;
  int id;
};

struct item {
  CERASTES_OWNING struct item *next;
  CERASTES_OWNING struct folder *sub;
  int size;
};

void folders_keep_two(struct folder *a, struct folder *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  (void)a;
  (void)b;
}

void folder_and_item(struct folder *f, struct item *i)
    CERASTES_REQUIRES((f == NULL || cerastes_owns_block(f)) && (i == NULL || cerastes_owns_block(i)))
    CERASTES_ENSURES((f == NULL || cerastes_owns_block(f)) && (i == NULL || cerastes_owns_block(i)))
{
  (void)f;
  (void)i;
}

void folders_pass_on(struct folder *a, struct folder *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && a != NULL && (b == NULL || cerastes_owns_block(b)) && b != NULL)
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
  folders_keep_two(a, b);
  folders_keep_two(b, a);
}

void both_empty(void)
{
  folders_keep_two(NULL, NULL);
  folder_and_item(NULL, NULL);
}
