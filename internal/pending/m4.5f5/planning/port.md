# M4.5f5 planning: the three consumer programs (2026-12-08)

The hand-written consumers of M4.5f5 (`.claude/plans/m4-5f5-owning-trees-and-mutual-cycles.md`, §1; the owner's answer
to question 564: "Three, plus nested lists"). No owed VeriFast port has a tree, a mutual cycle or a payload: the owner
named the forms, and these programs are the planning's. **They were not compiled or verified at the planning:** probe
P90 (d) builds each natively, spike S59 verifies their hand-written Viper, and Part D files them as
`tests/memory/own_tree_bst.c`, `own_tree_folders.c` and `own_list_records.c`. The annotations are only the contracts,
two loop invariants and one written `CERASTES_FOLD`; every other `fold` and `unfold` is inserted, and every measure is
implied. The invariants stand before their loops (P89 (d): EDG #3605).

## (T) A binary search tree: `own_tree_bst.c`

```c
#include <cerastes.h>
#include <stdbool.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_insert(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  if (t == NULL) {
    struct tree *n = (struct tree *)malloc(sizeof(struct tree));
    if (n == NULL) {
      abort();
    }
    n->left = NULL;
    n->right = NULL;
    n->value = v;
    return n;
  }
  if (v < t->value) {
    t->left = tree_insert(t->left, v);
  } else if (v > t->value) {
    t->right = tree_insert(t->right, v);
  }
  return t;
}

bool tree_contains(struct tree *t, int v)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  if (t == NULL) {
    return false;
  }
  if (v == t->value) {
    return true;
  }
  if (v < t->value) {
    struct tree *l = t->left;
    bool in_left = tree_contains(l, v);
    return in_left;
  }
  struct tree *r = t->right;
  bool in_right = tree_contains(r, v);
  return in_right;
}

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

int main(void)
{
  struct tree *root = NULL;
  root = tree_insert(root, 5);
  root = tree_insert(root, 3);
  root = tree_insert(root, 8);
  bool found = tree_contains(root, 3);
  (void)found;
  tree_dispose(root);
  return 0;
}
```

- **`tree_insert`.** The `requires` is the tree instance over `t` (item 5); the `ensures` is the instance over the
  result with `r != NULL` beside it. The fresh leaf is folded on demand at `return n;`: two empty instances, one per
  link (item 8). The `if` that reads `t->value` gets the inserted `unfold` of `t` (item 9). `t->left =
  tree_insert(t->left, v);` is item 11's rewriting: a local takes `t->left`, the call hands that subtree over and
  receives the new one, the store passes the value rule by its second disjunct (item 7). At `return t;` only `t` is
  open, and the fold on demand finds both subtrees held; the sibling row holds because the two subtrees' liveness
  cells are two cells. The measure is implied: the one instance of the `requires` (item 10); Silicon checks it at each
  recursive call, where the nested fact comes from the `unfold` of `t`.
- **`tree_contains`.** The subtree goes to the callee and comes back (an instance over a parameter in both clauses);
  each `return` then folds `t` back on demand. Written with locals on purpose: both call spellings are consumers.
- **`tree_dispose`.** `tree_dispose(t->left);` is item 11's argument form. Without the second call the right
  subtree is a `leak` at the function's end; a recursive call on `t` itself fails `termination`.
- **`main`.** `tree_insert(root, 5)` with `root == NULL` folds the empty instance at the call. Every call stands
  alone.

## (F) A folder tree, structures that own each other: `own_tree_folders.c`

```c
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

struct folder *folder_new(int id)
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct folder *f = (struct folder *)malloc(sizeof(struct folder));
  if (f == NULL) {
    abort();
  }
  f->items = NULL;
  f->id = id;
  return f;
}

void folder_add(struct folder *f, int size)
    CERASTES_REQUIRES(cerastes_owns_block(f))
    CERASTES_ENSURES(cerastes_owns_block(f))
{
  struct item *i = (struct item *)malloc(sizeof(struct item));
  if (i == NULL) {
    abort();
  }
  i->next = f->items;
  i->sub = NULL;
  i->size = size;
  f->items = i;
}

struct folder *folder_wrap(struct folder *inner, int id)
    CERASTES_REQUIRES(inner == NULL || cerastes_owns_block(inner))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct folder *f = (struct folder *)malloc(sizeof(struct folder));
  if (f == NULL) {
    abort();
  }
  struct item *i = (struct item *)malloc(sizeof(struct item));
  if (i == NULL) {
    abort();
  }
  i->next = NULL;
  i->sub = inner;
  i->size = 0;
  f->items = i;
  f->id = id;
  CERASTES_FOLD(cerastes_owns_block(i));
  return f;
}

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f));

void items_dispose(struct item *i)
    CERASTES_REQUIRES(i == NULL || cerastes_owns_block(i))
{
  if (i != NULL) {
    folder_dispose(i->sub);
    items_dispose(i->next);
    free(i);
  }
}

void folder_dispose(struct folder *f)
    CERASTES_REQUIRES(f == NULL || cerastes_owns_block(f))
{
  if (f != NULL) {
    items_dispose(f->items);
    free(f);
  }
}

int main(void)
{
  struct folder *a = folder_new(1);
  struct folder *b = folder_wrap(a, 2);
  folder_add(b, 10);
  folder_dispose(b);
  return 0;
}
```

- **The structures.** `folder` and `item` lie on one cycle of the owning graph (item 1), so each is a node; `item`
  has two links, to its own type and to `folder`. cerastes writes one predicate for each, nesting each other (item
  2). `struct item;` is declared first: the node test reads the front end's field lists in any order.
- **`folder_add`.** The block site over `f` covers the folder's one link leaf with the instance over `f->items`
  (item 4). At the function's end the new item is folded on demand: its `next` holds the old list, its `sub` is
  NULL (the empty instance of the folder's predicate).
- **`folder_wrap`.** Two nodes are open at the `return` (`f` and `i`): the fold on demand is one node deep, so the
  inner one is folded by hand, the one written `CERASTES_FOLD` of the three programs.
- **The disposers.** Two functions in one recursion cycle, each with the implied measure over its own instance;
  the measures are instances of two predicates, compared by Silicon's one nesting relation. Both calls of
  `items_dispose` use item 11's argument form.
- **`main`.** `folder_add(b, 10)` needs `b`'s block: the inserted `unfold` of `b` stands before the call (`b` is the
  argument of a parameter that carries an atom). `folder_dispose(b)` folds `b` back on demand.

## (E) Entries that each own a record, and shelves of entries: `own_list_records.c`

```c
#include <cerastes.h>
#include <stdlib.h>

struct record {
  int id;
  int score;
};

struct entry {
  CERASTES_OWNING struct entry *next;
  CERASTES_OWNING struct record *rec;
  int key;
};

struct shelf {
  CERASTES_OWNING struct shelf *next;
  CERASTES_OWNING struct entry *entries;
};

struct entry *entry_push(struct entry *rest, int key, int id)
    CERASTES_REQUIRES(rest == NULL || cerastes_owns_block(rest))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct entry *e = (struct entry *)malloc(sizeof(struct entry));
  if (e == NULL) {
    abort();
  }
  struct record *rec = (struct record *)malloc(sizeof(struct record));
  if (rec == NULL) {
    abort();
  }
  rec->id = id;
  rec->score = 0;
  e->next = rest;
  e->rec = rec;
  e->key = key;
  return e;
}

struct entry *entry_pop(struct entry *e)
    CERASTES_REQUIRES((e == NULL || cerastes_owns_block(e)) && e != NULL)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct entry *next = e->next;
  struct record *rec = e->rec;
  free(rec);
  free(e);
  return next;
}

void entries_dispose(struct entry *e)
    CERASTES_REQUIRES(e == NULL || cerastes_owns_block(e))
{
  CERASTES_INVARIANT(e == NULL || cerastes_owns_block(e))
  while (e != NULL) {
    struct entry *next = e->next;
    struct record *rec = e->rec;
    free(rec);
    free(e);
    e = next;
  }
}

struct shelf *shelf_push(struct shelf *rest, struct entry *entries)
    CERASTES_REQUIRES((rest == NULL || cerastes_owns_block(rest)) && (entries == NULL || cerastes_owns_block(entries)))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct shelf *s = (struct shelf *)malloc(sizeof(struct shelf));
  if (s == NULL) {
    abort();
  }
  s->next = rest;
  s->entries = entries;
  return s;
}

void shelves_dispose(struct shelf *s)
    CERASTES_REQUIRES(s == NULL || cerastes_owns_block(s))
{
  CERASTES_INVARIANT(s == NULL || cerastes_owns_block(s))
  while (s != NULL) {
    struct shelf *next = s->next;
    struct entry *entries = s->entries;
    entries_dispose(entries);
    free(s);
    s = next;
  }
}

int main(void)
{
  struct entry *e = NULL;
  e = entry_push(e, 1, 10);
  e = entry_push(e, 2, 20);
  e = entry_pop(e);
  struct shelf *s = NULL;
  s = shelf_push(s, e);
  shelves_dispose(s);
  return 0;
}
```

- **The structures.** `entry` is a node whose one link points to its own type, with a payload `rec` (a plain
  structure): its predicate holds the record's block as a clause (item 2), and its texts stay "the list `e` owns".
  `shelf` is a node whose second link, `entries`, points into another cycle (question 564's nested lists): its
  predicate nests the entry list's.
- **`entry_push`.** The store `e->rec = rec` is record 0055 item 4's (a block the function holds). At `return e;`
  the fold on demand runs the payload's rows (the whole allocation, every cell written) after the link's.
- **`entry_pop` and `entries_dispose`.** After the inserted `unfold` the record's block is at top level, so
  `free(rec)` finds it; `rec` may be NULL (the clause is guarded), which `free` allows. The loop is a predicate loop
  whose body declares `next` and `rec`; without `free(rec)` the back edge's token row reports the `leak`.
- **`shelf_push`.** Two instances of two node predicates in one `requires`: item 6's pair row, so `shelf_push(NULL,
  NULL)` verifies.
- **`shelves_dispose`.** A predicate loop that hands the entries of each shelf, a variable its body declares, to
  their disposer.
- **`main`.** Every call stands alone; `e` goes into the shelf, and the shelf's disposer frees everything.

## Not in the programs, by design

- No block site over a tree node and no two trees in one contract: item 6's pair rule (question 568) is tested in
  small tests (`tests/memory/own_tree_*`), not here.
- No `CERASTES_DECREASES` on a function: every measure is implied; the written form is the Annotations page's
  example.
- No string payload (`CERASTES_OWNING char *name`): M4.6.
- No structure variable, no `owning` local and no getter over a node: M8, as for a list (record 0071 item 3).
- No walk that keeps its list in a loop (a count, a search over the entries): segments, M4.5f3; `tree_contains`
  keeps its tree because recursion hands each subtree out and back.
