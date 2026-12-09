// expect: error permission @ L42
// mode: c23, c++20
// twin: tests/memory/own_nodes_pair_folders.c
// Pins: 0073 item 6 (`a == b != NULL` at a call, a mutual predicate): `folders_pass_same` passes its one non-null folder for both instances of `folders_keep_two`: the pair row `a == null || a != b` fails: one `permission` at the call
// Pre-registered from record 0073 items 6 and own_tree_pair_same_tree.c's pattern, before any run; one error (UNSURE: Silicon's own exhale of the second unit stands behind the row)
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

void folders_pass_same(struct folder *a)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && a != NULL)
    CERASTES_ENSURES(a == NULL || cerastes_owns_block(a))
{
  folders_keep_two(a, a);  // <- here
}

void both_empty(void)
{
  folders_keep_two(NULL, NULL);
  folder_and_item(NULL, NULL);
}
