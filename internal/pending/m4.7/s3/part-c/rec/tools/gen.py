#!/usr/bin/env python3
# The value clause over a predicate's own member in a recursive predicate and under a guard; the pointer is `fp_t` as in
# ../spike.  `h->cb != NULL` is not written: edit.py splices it into the emitted predicate and its fold rows.
import os

HEAD = """#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef unsigned long long fp_t;

static int inc(int x)
    CERASTES_ENSURES(r, r == (x < 100 ? x + 1 : x))
{
  return x < 100 ? x + 1 : x;
}

int fnptr_ext_k(int x, fp_t fp)
    CERASTES_REQUIRES(true);

int fnptr_call_k(int x, fp_t fp)
    CERASTES_REQUIRES(fp != 0)
{
  if (fp == 1) {
    return inc(x);
  }
  return fnptr_ext_k(x, fp);
}
"""

LIST = HEAD.replace("#include <cerastes.h>", "#include <cerastes.h>\n#include <limits.h>") + """
struct node {
  struct node *next;
  fp_t cb;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE int nodes_count(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, 0 <= r && r <= INT_MAX)
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : 1 + nodes_count(n->next));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next) && nodes_count(n->next) < INT_MAX);
}

struct node *push(struct node *head)
    CERASTES_REQUIRES(nodes(head) && nodes_count(head) < INT_MAX)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == cerastes_old_value(nodes_count(head)) + 1)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = head;
  n->cb = %(push)s;
  CERASTES_FOLD(nodes(n));
  return n;
}

int fire_first(struct node *head, int x)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  if (head == NULL) {
    return x;
  }
  CERASTES_UNFOLD(nodes(head));
  int r = fnptr_call_k(x, head->cb);
  CERASTES_FOLD(nodes(head));
  return r;
}

int fire_all(struct node *head, int x)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(r, nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
    CERASTES_DECREASES(nodes_count(head))
{
  if (head == NULL) {
    return x;
  }
  CERASTES_UNFOLD(nodes(head));
  int y = fnptr_call_k(x, head->cb);
  %(body)s
}

void clear_first(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  if (head == NULL) {
    return;
  }
  CERASTES_UNFOLD(nodes(head));
  head->cb = %(first)s;
  CERASTES_FOLD(nodes(head));
}

void set_second(struct node *head)
    CERASTES_REQUIRES(nodes(head))
    CERASTES_ENSURES(nodes(head) && nodes_count(head) == cerastes_old_value(nodes_count(head)))
{
  if (head == NULL) {
    return;
  }
  CERASTES_UNFOLD(nodes(head));
  struct node *t = head->next;
  if (t != NULL) {
    CERASTES_UNFOLD(nodes(t));
    t->cb = %(second)s;
    CERASTES_FOLD(nodes(t));
  }
  CERASTES_FOLD(nodes(head));
}

struct node *two(void)
    CERASTES_ENSURES(r, nodes(r) && nodes_count(r) == 2)
{
  struct node *a = (struct node *)malloc(sizeof(struct node));
  struct node *b = (struct node *)malloc(sizeof(struct node));
  if (a == NULL || b == NULL) {
    abort();
  }
  a->next = NULL;
  a->cb = %(tail)s;
  b->next = a;
  b->cb = 1;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(a));
  CERASTES_FOLD(nodes(b));
  return b;
}

void dispose(struct node *head)
    CERASTES_REQUIRES(nodes(head))
{
  CERASTES_INVARIANT(nodes(head))
  CERASTES_DECREASES(nodes_count(head))
  while (head != NULL) {
    CERASTES_UNFOLD(nodes(head));
    struct node *next = head->next;
    free(head);
    head = next;
  }
  CERASTES_UNFOLD(nodes(head));
}

int main(void)
{
  struct node *h = NULL;
  CERASTES_FOLD(nodes(h));
  h = push(h);
  h = push(h);
  int r = fire_first(h, 1);
  r = fire_all(h, r);
  clear_first(h);
  set_second(h);
  r = fire_all(h, r);
  dispose(h);
  struct node *t = two();
  r = fire_all(t, r);
  dispose(t);
  (void)r;
  return 0;
}
"""

GUARD = HEAD + """
struct holder {
  fp_t cb;
};

CERASTES_PREDICATE bool holder(struct holder *h)
{
  return h == NULL || (cerastes_owns_block(h));
}

static int run(struct holder *h, int x)
    CERASTES_REQUIRES(holder(h))
    CERASTES_ENSURES(r, holder(h))
{
  if (h == NULL) {
    return x;
  }
  CERASTES_UNFOLD(holder(h));
  int r = fnptr_call_k(x, h->cb);
  %(mid)s
  CERASTES_FOLD(holder(h));
  return r;
}

int main(void)
{
  struct holder *none = NULL;
  CERASTES_FOLD(holder(none));
  int a = run(none, 1);
  CERASTES_UNFOLD(holder(none));
  struct holder *h = (struct holder *)%(alloc)s;
  if (h == NULL) {
    abort();
  }
  %(store)s
  CERASTES_FOLD(holder(h));
  int b = run(h, 1);
  CERASTES_UNFOLD(holder(h));
  free(h);
  (void)a;
  (void)b;
  return 0;
}
"""

BODY = "struct node *next = head->next;\n  int z = fire_all(next, y);\n  CERASTES_FOLD(nodes(head));\n  return z;"
L = dict(push="1", body=BODY, first="1", second="1", tail="1")
M = "malloc(sizeof(struct holder))"
G = dict(mid="", alloc=M, store="h->cb = 1;")
progs = {
    "list": LIST % L,
    "list_noclause_fail": LIST % L,
    "list_push_null_fail": LIST % dict(L, push="0"),
    "list_tail_null_fail": LIST % dict(L, tail="0"),
    "list_clear_first_fail": LIST % dict(L, first="0"),
    "list_set_second_null_fail": LIST % dict(L, second="0"),
    "list_measure_fail": LIST % dict(L, body="CERASTES_FOLD(nodes(head));\n  int z = fire_all(head, y);\n  return z;"),
    "guard": GUARD % G,
    "guard_noclause_fail": GUARD % G,
    "guard_fold_null_fail": GUARD % dict(G, store="h->cb = 0;"),
    "guard_fold_calloc_fail": GUARD % dict(G, alloc="calloc(1, sizeof(struct holder))", store=""),
    "guard_fold_uninit_fail": GUARD % dict(G, store=""),
    "guard_refold_null_fail": GUARD % dict(G, mid="h->cb = 0;"),
}
os.makedirs("c", exist_ok=True)
for name, text in progs.items():
    open("c/%s.c" % name, "w").write(text)
print(len(progs))
