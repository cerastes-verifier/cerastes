// expect: error leak @ L47
// mode: c23, c++20
// twin: tests/memory/own_nodes_payload_item.c
// Pins: 0073 items 8 and 12: `item_push` allocates a record and stores NULL into `i->rec` instead: the record's token is held at the end: one `leak` at the closing brace (the links' rows hold)
// Pre-registered from record 0073 items 8 and 12, one error at the closing brace, before any run
#include <cerastes.h>
#include <stdlib.h>

struct item;

struct folder {
  CERASTES_OWNING struct item *items;
  int id;
};

struct record {
  int id;
  int score;
};

struct item {
  CERASTES_OWNING struct item *next;
  CERASTES_OWNING struct folder *sub;
  CERASTES_OWNING struct record *rec;
  int size;
};

struct item *item_push(struct item *rest, int size, int id)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct item *i = (struct item *)malloc(sizeof(struct item));
  if (i == NULL) {
    abort();
  }
  struct record *rec = (struct record *)malloc(sizeof(struct record));
  if (rec == NULL) {
    abort();
  }
  rec->id = id;
  rec->score = 0;
  i->next = rest;
  i->sub = NULL;
  i->rec = NULL;
  i->size = size;
  return i;
}  // <- here
