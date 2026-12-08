// Source of list_bare.vpr(+.map) in this directory, as the lint fixture of ListPredicateTests (record 0071 item 14).
// Produced by: cd <a directory with this file> && build/cerastes verify list_bare.c --std=c++20 --keep-vpr   (the worktree build of M4.5f4 session 2 Part B, 2026-12-08 00:41Z); the .vpr and .map are copied unedited.
// (The .map names the source lines of the file WITHOUT these three header lines, under its original name; the .vpr was produced from that original.)
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void touch(struct node *m)
    CERASTES_REQUIRES(m == NULL || cerastes_owns_block(m))
    CERASTES_ENSURES(m == NULL || cerastes_owns_block(m))
{
}

void sink(struct node *m)
    CERASTES_REQUIRES(m == NULL || cerastes_owns_block(m))
{
  touch(m);
  if (m != NULL) {
    abort();
  }
}
