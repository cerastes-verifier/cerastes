#!/usr/bin/env python3
"""Writes the drafts of S18 H2 (tests/memory/...) and the `b` files of the pairs.

One entry per form.  `// <- here` marks a line that the test expects a report at;
the expect lines are computed from the marks, never typed.
"""
import os
import shutil

ROOT = os.path.dirname(os.path.abspath(__file__))
DRAFT = os.path.join(ROOT, "drafts", "tests", "memory")
PAIRS = os.path.join(ROOT, "pairs")
BOTH = "c23, c++20"
MARK = "// <- here"
TAG = "cerastes-unsupported_annotation"

HEADERS = {}
NEG = []
POS = []

ATTR = "#include <cerastes.h>\n"
STDLIB = "#include <stdlib.h>\n"


def header(name, body, guard=True):
    if guard:
        g = name.upper().replace(".", "_")
        body = f"#ifndef {g}\n#define {g}\n{body}#endif\n"
    HEADERS[name] = body


def neg(name, pins, a, b=None, ext="c", mode="c23", c_only=None, twin=None):
    NEG.append(dict(name=name, ext=ext, pins=pins, a=a, b=b, mode=mode, c_only=c_only, twin=twin))


def pos(name, pins, src, ext="c", mode="c23", c_only=None):
    POS.append(dict(name=name, ext=ext, pins=pins, src=src, mode=mode, c_only=c_only))


def inc(name):
    return f'#include "../headers/own_text_structure_{name}.h"\n'


def pinc(name):
    return f'#include "headers/own_text_structure_{name}.h"\n'


def H(name, body):
    header(f"own_text_structure_{name}.h", ATTR + "\n" + body)


def two(a_name="widget", a_members="int n;\n  int m;", b_members="int n;"):
    """The two definitions of one structure: a's (marked) and b's."""
    return (f"struct {a_name} {{  {MARK}\n  {a_members}\n}};\n",
            f"struct {a_name} {{\n  {b_members}\n}};\n")


DEF_A, DEF_B = two()
NO_COMPLETE_CPP = "C++ refuses `cerastes_owns(*w)` while the structure is incomplete (question 1019)"

# ---------------------------------------------------------------- the atoms over the structure
H("block", "struct widget;\n\nvoid widget_set(struct widget *w, int k)\n"
  "    CERASTES_REQUIRES(cerastes_owns_block(w) && 0 <= k)\n    CERASTES_ENSURES(cerastes_owns_block(w));\n")
neg("block", "a header's `cerastes_owns_block` over a structure this file defines: its members are what the block is",
    a=inc("block") + "\n" + DEF_A + "\nvoid widget_set(struct widget *w, int k)\n{\n  w->n = k;\n  w->m = k;\n}\n",
    b=STDLIB + inc("block") + "\n" + DEF_B + "\nint main(void)\n{\n  struct widget *p = (struct widget *)malloc(sizeof(struct widget));\n"
      "  if (p == NULL)\n  {\n    return 0;\n  }\n  p->n = 0;\n  widget_set(p, 1);\n  free(p);\n  return 0;\n}\n",
    c_only="the `b` half and the pointer cast of `malloc` are C here")

H("range", "struct widget;\n\nvoid widget_clear(struct widget *v, int n)\n"
  "    CERASTES_REQUIRES(n == 2 && cerastes_owns_range(v, n))\n    CERASTES_ENSURES(cerastes_owns_range(v, n));\n")
neg("range", "a header's range atom over a structure this file defines: the element's size is this file's",
    a=inc("range") + "\n" + DEF_A + "\nvoid widget_clear(struct widget *v, int n)\n{\n  v[1].n = 0;\n}\n",
    b=inc("range") + "\n" + DEF_B + "\nint main(void)\n{\n  struct widget v[3] = {{1}, {2}, {3}};\n  widget_clear(v, 2);\n"
      "  CERASTES_CHECK(v[2].n == 3);\n  return v[2].n == 3 ? 0 : 1;\n}\n",
    c_only="the header's range atom over an incomplete element type")

H("reads", "struct widget;\n\nvoid widget_look(struct widget *w)\n"
  "    CERASTES_REQUIRES(cerastes_reads(*w))\n    CERASTES_ENSURES(cerastes_reads(*w));\n")
neg("reads", "a header's `cerastes_reads` over a structure this file defines: the body reads a member the caller's structure lacks",
    a=inc("reads") + "\n" + DEF_A + "\nvoid widget_look(struct widget *w)\n{\n  [[maybe_unused]] int got = w->m;\n  CERASTES_CHECK(got == w->m);\n}\n",
    b=inc("reads") + "\n" + DEF_B + "\nint main(void)\n{\n  struct widget v = {1};\n  widget_look(&v);\n  return 0;\n}\n",
    c_only=NO_COMPLETE_CPP)

H("live", "struct widget;\n\nvoid widget_seen(struct widget *w)\n    CERASTES_REQUIRES(cerastes_live(w));\n")
neg("live", "a header's `cerastes_live` over a structure this file defines: refused more widely than the hole needs (record 0076 item 30)",
    a=inc("live") + "\n" + DEF_A + "\nvoid widget_seen(struct widget *w)\n{\n}\n",
    c_only="one mode is enough")

H("predicate", "struct widget;\n\nCERASTES_PREDICATE bool has_widget(struct widget *w)\n{\n  return cerastes_owns_block(w);\n}\n\n"
  "void widget_set(struct widget *w)\n    CERASTES_REQUIRES(has_widget(w))\n    CERASTES_ENSURES(has_widget(w));\n")
neg("predicate", "a header's predicate over a structure this file defines, in the header's contract",
    a=inc("predicate") + "\n" + DEF_A + "\nvoid widget_set(struct widget *w)\n{\n  CERASTES_UNFOLD(has_widget(w));\n"
      "  w->n = 1;\n  w->m = 1;\n  CERASTES_FOLD(has_widget(w));\n}\n",
    c_only=NO_COMPLETE_CPP)

H("predicate_body", "struct widget;\n\nCERASTES_PREDICATE bool has_widget(struct widget *w)\n{\n  return cerastes_owns_block(w);\n}\n")
neg("predicate_body", "the body of a header's predicate owns a structure this file defines, reached by this file's own contract",
    a=inc("predicate_body") + "\n" + DEF_A + "\nvoid widget_set(struct widget *w)\n    CERASTES_REQUIRES(has_widget(w))\n"
      "    CERASTES_ENSURES(has_widget(w))\n{\n  CERASTES_UNFOLD(has_widget(w));\n  w->m = 1;\n  CERASTES_FOLD(has_widget(w));\n}\n",
    c_only=NO_COMPLETE_CPP)

# a predicate of the header whose body owns it through a member of a header's structure
H("predicate_member", "struct widget;\nstruct wrap {\n  struct widget *in;\n};\n\n"
  "CERASTES_PREDICATE bool has_widget(struct widget *w)\n{\n  return cerastes_owns_block(w);\n}\n\n"
  "CERASTES_PREDICATE bool has_inner(struct wrap *w)\n{\n  return cerastes_owns_block(w) && has_widget(w->in);\n}\n\n"
  "void wrap_set(struct wrap *w)\n    CERASTES_REQUIRES(has_inner(w))\n    CERASTES_ENSURES(has_inner(w));\n")
neg("predicate_member", "a header's predicate whose body owns a structure of this file through a member of the header's structure",
    a=inc("predicate_member") + "\n" + DEF_A + "\nvoid wrap_set(struct wrap *w)\n{\n  CERASTES_UNFOLD(has_inner(w));\n"
      "  struct widget *p = w->in;\n  CERASTES_UNFOLD(has_widget(p));\n  p->m = 1;\n  CERASTES_FOLD(has_widget(p));\n"
      "  CERASTES_FOLD(has_inner(w));\n}\n",
    c_only=NO_COMPLETE_CPP)

# ---------------------------------------------------------------- the `owning` markers
H("owning_param", "struct widget;\n\nvoid widget_drop(struct widget *w CERASTES_OWNING);\n")
neg("owning_param", "a header's bare `CERASTES_OWNING` parameter over a structure this file defines",
    a="#include <stddef.h>\n" + inc("owning_param") + "\n" + DEF_A + "\nvoid widget_drop(struct widget *w CERASTES_OWNING)\n{\n"
      "  if (w == NULL)\n  {\n    return;\n  }\n  w->m = 0;\n}\n",
    b=inc("owning_param") + "\n" + DEF_B + "\nint main(void)\n{\n  struct widget v[2] = {{0}, {7}};\n  widget_drop(&v[0]);\n"
      "  CERASTES_CHECK(v[1].n == 7);\n  return v[1].n == 7 ? 0 : 1;\n}\n")

H("owning_count_param", "struct widget;\n\nvoid widget_drop_all(int n, struct widget *v CERASTES_OWNING_N(n))\n"
  "    CERASTES_REQUIRES(n == 2);\n")
neg("owning_count_param", "a header's `CERASTES_OWNING_N` parameter over a structure this file defines",
    a="#include <stddef.h>\n" + inc("owning_count_param") + "\n" + DEF_A +
      "\nvoid widget_drop_all(int n, struct widget *v CERASTES_OWNING_N(n))\n{\n  if (v == NULL)\n  {\n    return;\n  }\n  v[1].m = 0;\n}\n",
    b=inc("owning_count_param") + "\n" + DEF_B + "\nint main(void)\n{\n  struct widget v[4] = {{0}, {0}, {0}, {7}};\n"
      "  widget_drop_all(2, v);\n  CERASTES_CHECK(v[3].n == 7);\n  return v[3].n == 7 ? 0 : 1;\n}\n")

H("owning_result", "struct widget;\n\nCERASTES_OWNING struct widget *widget_new(void);\n")
neg("owning_result", "a header's `CERASTES_OWNING` result over a structure this file defines: the caller's size is not the callee's",
    a=STDLIB + inc("owning_result") + "\n" + DEF_A + "\nstruct widget *widget_new(void)\n{\n"
      "  return (struct widget *)calloc(1, sizeof(struct widget));\n}\n",
    b=STDLIB + inc("owning_result") + "\n" + "struct widget {\n  int n;\n  int m;\n  int extra;\n};\n" +
      "\nint main(void)\n{\n  struct widget *p = widget_new();\n  if (p == NULL)\n  {\n    return 0;\n  }\n  p->extra = 1;\n  free(p);\n  return 0;\n}\n",
    c_only="the `b` half casts the pointer of `calloc` here")

H("member", "struct widget;\nstruct handle {\n  struct widget *in CERASTES_OWNING;\n};\n\n"
  "void handle_set(struct handle *h, int k)\n    CERASTES_REQUIRES(cerastes_owns(*h) && 0 <= k && h->in != nullptr)\n"
  "    CERASTES_ENSURES(cerastes_owns(*h) && h->in == cerastes_old(h->in));\n")
neg("member", "a structure of this file as the pointee of an `owning` member of a header's structure that the header's contract owns",
    a=inc("member") + "\n" + DEF_A + "\nvoid handle_set(struct handle *h, int k)\n{\n  struct widget *p = h->in;\n  p->n = k;\n  p->m = k;\n}\n",
    b=STDLIB + inc("member") + "\n" + DEF_B + "\nint main(void)\n{\n  struct handle *h = (struct handle *)malloc(sizeof(struct handle));\n"
      "  struct widget *w = (struct widget *)malloc(sizeof(struct widget));\n"
      "  if (h == NULL || w == NULL)\n  {\n    free(h);\n    free(w);\n    return 0;\n  }\n  w->n = 0;\n  h->in = w;\n  handle_set(h, 1);\n"
      "  free(h->in);\n  free(h);\n  return 0;\n}\n",
    c_only="the `b` half casts the pointers of `malloc` here")

H("member_deep", "struct widget;\nstruct mid {\n  struct widget *in CERASTES_OWNING;\n};\nstruct handle {\n  struct mid *mid CERASTES_OWNING;\n};\n\n"
  "void handle_set(struct handle *h, int k)\n    CERASTES_REQUIRES(cerastes_owns(*h) && 0 <= k && h->mid != nullptr && h->mid->in != nullptr)\n"
  "    CERASTES_ENSURES(cerastes_owns(*h) && h->mid == cerastes_old(h->mid) && h->mid->in == cerastes_old(h->mid->in));\n")
neg("member_deep", "a structure of this file behind two `owning` members of header structures",
    a=inc("member_deep") + "\n" + DEF_A + "\nvoid handle_set(struct handle *h, int k)\n{\n  struct mid *q = h->mid;\n  struct widget *p = q->in;\n"
      "  p->n = k;\n  p->m = k;\n}\n",
    b=STDLIB + inc("member_deep") + "\n" + DEF_B + "\nint main(void)\n{\n  struct handle *h = (struct handle *)malloc(sizeof(struct handle));\n"
      "  struct mid *q = (struct mid *)malloc(sizeof(struct mid));\n  struct widget *w = (struct widget *)malloc(sizeof(struct widget));\n"
      "  if (h == NULL || q == NULL || w == NULL)\n  {\n    free(h);\n    free(q);\n    free(w);\n    return 0;\n  }\n"
      "  w->n = 0;\n  q->in = w;\n  h->mid = q;\n  handle_set(h, 1);\n  free(h->mid->in);\n  free(h->mid);\n  free(h);\n  return 0;\n}\n",
    c_only="the `b` half casts the pointers of `malloc` here")

# ---------------------------------------------------------------- an `owning` global of the header
H("global", "struct widget;\n\nextern struct widget *own_text_global CERASTES_OWNING;\n\nvoid global_keep(void)\n"
  "    CERASTES_REQUIRES(cerastes_owns(own_text_global))\n"
  "    CERASTES_ENSURES(cerastes_owns(own_text_global) && own_text_global == cerastes_old(own_text_global));\n")
neg("global", "an `owning` global of the header that its contract owns, over a structure this file defines",
    a="#include <stddef.h>\n" + inc("global") + "\n" + DEF_A + "\nstruct widget *own_text_global CERASTES_OWNING;\n\n"
      "void global_keep(void)\n{\n  if (own_text_global != NULL)\n  {\n    own_text_global->m = 1;\n  }\n}\n",
    b=STDLIB + inc("global") + "\n" + DEF_B + "\nstruct widget *own_text_global CERASTES_OWNING;\n\nint main(void)\n{\n"
      "  own_text_global = (struct widget *)malloc(sizeof(struct widget));\n  if (own_text_global != NULL)\n  {\n"
      "    own_text_global->n = 0;\n  }\n  global_keep();\n  free(own_text_global);\n  own_text_global = NULL;\n  return 0;\n}\n")

H("global_member", "struct widget;\nstruct handle {\n  struct widget *in CERASTES_OWNING;\n  int n;\n};\n\n"
  "extern struct handle *own_text_holder CERASTES_OWNING;\n\nvoid holder_keep(void)\n"
  "    CERASTES_REQUIRES(cerastes_owns(own_text_holder) && own_text_holder != nullptr)\n"
  "    CERASTES_ENSURES(cerastes_owns(own_text_holder) && own_text_holder == cerastes_old(own_text_holder));\n")
neg("global_member", "an `owning` global of the header that its contract owns, a structure of this file behind its `owning` member",
    a="#include <stddef.h>\n" + inc("global_member") + "\n" + DEF_A + "\nstruct handle *own_text_holder CERASTES_OWNING;\n\n"
      "void holder_keep(void)\n{\n  if (own_text_holder->in != NULL)\n  {\n    own_text_holder->in->m = 1;\n  }\n}\n")

# ---------------------------------------------------------------- a header's macro that writes a part of the argument
header("own_text_structure_owns_all.h", ATTR + "\n#define OWN_TEXT_OWNS_ALL(p) CERASTES_REQUIRES(cerastes_owns(*p))\n")
neg("owns_all", "refused as a listed limit (item 30): the `*` of the atom is the header's text, used over this file's own structure; "
    "the way out is `cerastes_owns_block(p)`, whose argument is this file's (own_text_structure_owned_macro.c)",
    a=inc("owns_all") + f"\nstruct widget {{  {MARK}\n  int n;\n}};\n\nvoid widget_set(struct widget *w)\n    OWN_TEXT_OWNS_ALL(w)\n{{\n  w->n = 1;\n}}\n")

# ---------------------------------------------------------------- an array, a union, a typedef
H("array", "extern int own_text_table[];\n\nvoid table_fill(void)\n    CERASTES_REQUIRES(cerastes_owns(own_text_table))\n"
  "    CERASTES_ENSURES(cerastes_owns(own_text_table));\n")
neg("array", "`extern int table[];` owned by the header's contract, the bound given by this file's definition",
    a=inc("array") + f"\nint own_text_table[2];  {MARK}\n\nvoid table_fill(void)\n{{\n  own_text_table[1] = 1;\n}}\n",
    b=inc("array") + "\nint own_text_table[1];\n\nint main(void)\n{\n  table_fill();\n  return 0;\n}\n")

H("typedef", "struct widget;\ntypedef struct widget widget_t;\n\nvoid widget_set(widget_t *w, int k)\n"
  "    CERASTES_REQUIRES(cerastes_owns(*w) && 0 <= k)\n    CERASTES_ENSURES(cerastes_owns(*w));\n")
neg("typedef", "a structure behind the header's `typedef struct widget widget_t;`",
    a=inc("typedef") + "\n" + DEF_A + "\nvoid widget_set(widget_t *w, int k)\n{\n  w->n = k;\n  w->m = k;\n}\n",
    b=inc("typedef") + "\n" + DEF_B + "\nint main(void)\n{\n  widget_t v[2] = {{0}, {7}};\n  widget_set(&v[0], 1);\n"
      "  CERASTES_CHECK(v[1].n == 7);\n  return v[1].n == 7 ? 0 : 1;\n}\n",
    c_only=NO_COMPLETE_CPP)

# ---------------------------------------------------------------- a contract type
H("contract_type", "struct widget;\n\ntypedef void widget_fn(struct widget *w)\n    CERASTES_REQUIRES(cerastes_owns_block(w))\n"
  "    CERASTES_ENSURES(cerastes_owns_block(w));\n\nwidget_fn *widget_setter(void)\n    CERASTES_ENSURES(r, r != nullptr);\n")
neg("contract_type", "a header's contract type owns a structure this file defines",
    a=inc("contract_type") + "\n" + DEF_A + "\nstatic void set_both(struct widget *w)\n    CERASTES_REQUIRES(cerastes_owns_block(w))\n"
      "    CERASTES_ENSURES(cerastes_owns_block(w))\n{\n  w->n = 1;\n  w->m = 1;\n}\n\nwidget_fn *widget_setter(void)\n{\n  return set_both;\n}\n",
    b=STDLIB + inc("contract_type") + "\n" + DEF_B + "\nint main(void)\n{\n  struct widget *p = (struct widget *)malloc(sizeof(struct widget));\n"
      "  if (p == NULL)\n  {\n    return 0;\n  }\n  p->n = 0;\n  widget_fn *set = widget_setter();\n  set(p);\n  free(p);\n  return 0;\n}\n",
    c_only="the `b` half casts the pointer of `malloc` here")

# ---------------------------------------------------------------- C++
H("class", "class widget;\n\nvoid widget_set(widget *w)\n    CERASTES_REQUIRES(cerastes_owns_block(w))\n    CERASTES_ENSURES(cerastes_owns_block(w));\n")
neg("class", "a class this file defines, owned as a block by the header's contract", ext="cpp", mode="c++20",
    a=inc("class") + f"\nclass widget {{  {MARK}\npublic:\n  int n;\n  int m;\n}};\n\nvoid widget_set(widget *w)\n{{\n  w->n = 1;\n  w->m = 1;\n}}\n",
    b="#include <cstdlib>\n" + inc("class") + "\nclass widget {\npublic:\n  int n;\n};\n\nint main()\n{\n"
      "  widget *p = static_cast<widget *>(std::malloc(sizeof(widget)));\n  if (p == nullptr)\n  {\n    return 0;\n  }\n  p->n = 0;\n  widget_set(p);\n  std::free(p);\n  return 0;\n}\n")

# ================================================================ must-verify
H("opaque", "struct widget;\n\nstruct widget *widget_pick(struct widget *a, struct widget *b)\n    CERASTES_ENSURES(r, r == a);\n\n"
  "int widget_check(struct widget *a, struct widget *b)\n    CERASTES_REQUIRES(a != nullptr && a == b)\n    CERASTES_ENSURES(r, r == 1);\n")
pos("opaque", "an opaque structure that the header's contracts only compare, and that this file passes on",
    "#include <stddef.h>\n" + pinc("opaque") + "\nstruct widget {\n  int n;\n};\n\nstruct widget *widget_chain(struct widget *a, struct widget *b)\n"
    "    CERASTES_REQUIRES(cerastes_live(a) && cerastes_live(b) && a == b)\n    CERASTES_ENSURES(cerastes_live(a) && cerastes_live(b))\n"
    "    CERASTES_ENSURES(r, r == a)\n{\n  return widget_pick(a, b);\n}\n\nint main(void)\n{\n  struct widget v = {0};\n"
    "  [[maybe_unused]] int got = widget_check(&v, &v);\n  CERASTES_CHECK(got == 1);\n  [[maybe_unused]] struct widget *p = widget_chain(&v, &v);\n  CERASTES_CHECK(p == &v);\n"
    "  return 0;\n}\n",
    mode=BOTH)

H("private", "struct widget;\n\nvoid widget_set(struct widget *w, int k)\n"
  "    CERASTES_REQUIRES(cerastes_owns(*w) && 0 <= k)\n    CERASTES_ENSURES(cerastes_owns(*w));\n")
header("own_text_structure_private_def.h", "struct widget {\n  int n;\n  int m;\n};\n")
pos("private", "the structure is completed in a private header that only this file includes: the way out",
    pinc("private") + '#include "headers/own_text_structure_private_def.h"\n\nvoid widget_set(struct widget *w, int k)\n{\n  w->n = k;\n  w->m = k;\n}\n\n'
    "int main(void)\n{\n  struct widget v = {0, 0};\n  widget_set(&v, 1);\n  return 0;\n}\n",
    c_only=NO_COMPLETE_CPP)

H("extern_scalar", "extern int own_text_counter;\n\nvoid counter_bump(void)\n    CERASTES_REQUIRES(cerastes_owns(own_text_counter) && own_text_counter < 10)\n"
  "    CERASTES_ENSURES(cerastes_owns(own_text_counter));\n")
pos("extern_scalar", "`extern int counter;` in the header, defined in this file, named by the header's contract",
    pinc("extern_scalar") + "\nint own_text_counter;\n\nvoid counter_bump(void)\n{\n  own_text_counter = own_text_counter + 1;\n}\n\n"
    "int main(void)\n{\n  return 0;\n}\n")

header("own_text_structure_owned.h", ATTR + "\n#define OWN_TEXT_OWNED(p) CERASTES_REQUIRES(cerastes_owns_block(p)) CERASTES_ENSURES(cerastes_owns_block(p))\n")
pos("owned_macro", "a header's contract macro that this file invokes over its own structure: this file's own contract",
    pinc("owned") + "\nstruct widget {\n  int n;\n};\n\nvoid widget_set(struct widget *w)\n    OWN_TEXT_OWNED(w)\n{\n  w->n = 1;\n}\n\n"
    "int main(void)\n{\n  return 0;\n}\n",
    mode=BOTH)

header("own_text_structure_any.h", ATTR + "\nint any_value(void)\n    CERASTES_ENSURES(r, r == 1);\n")

pos("own_contract", "this file's own contracts with `cerastes_old`, `cerastes_whole` and `cerastes_seq` over its own typedef and structure",
    "#include <cerastes.h>\n#include <limits.h>\n#include <stdlib.h>\n" + pinc("any") + "\ntypedef int count_t;\n\n"
    "struct node {\n  struct node *next;\n  count_t value;\n};\n\nstruct box {\n  count_t n;\n};\n\nint any_value(void)\n{\n  return 1;\n}\n\n"
    "void box_bump(struct box *b)\n    CERASTES_REQUIRES(cerastes_owns(*b) && b->n < 10)\n"
    "    CERASTES_ENSURES(cerastes_owns(*b) && b->n == cerastes_old(b->n) + 1)\n{\n  b->n = b->n + 1;\n}\n\n"
    "CERASTES_PREDICATE bool nodes(struct node *n);\n\n"
    "CERASTES_PURE cerastes_seq(count_t) node_values(struct node *n)\n    CERASTES_REQUIRES(nodes(n))\n    CERASTES_DECREASES(nodes(n))\n{\n"
    "  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(count_t) : cerastes_seq_concat(cerastes_seq_of(count_t, n->value), node_values(n->next)));\n}\n\n"
    "CERASTES_PREDICATE bool nodes(struct node *n)\n{\n  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));\n}\n\n"
    "void nodes_walk(struct node *head)\n    CERASTES_REQUIRES(nodes(head))\n"
    "    CERASTES_ENSURES(nodes(head) && node_values(head) == cerastes_old_value(node_values(head)))\n{\n  struct node *n = head;\n"
    "  CERASTES_GHOST(cerastes_seq(count_t) done = cerastes_seq_empty(count_t));\n"
    "  CERASTES_INVARIANT(nodes(n) && cerastes_seq_concat(done, node_values(n)) == cerastes_old_value(node_values(head)))\n"
    "  CERASTES_DECREASES(cerastes_seq_len(node_values(n)))\n"
    "  CERASTES_KEEPS(true, cerastes_whole(node_values(n)) == cerastes_seq_concat(done, node_values(n)))\n"
    "  while (n != NULL) {\n    CERASTES_UNFOLD(nodes(n));\n    count_t v = n->value; (void)v;\n"
    "    CERASTES_GHOST(done = cerastes_seq_concat(done, cerastes_seq_of(count_t, v)));\n    n = n->next;\n  }\n}\n\n"
    "int main(void)\n{\n  struct box b = {0};\n  box_bump(&b);\n  CERASTES_CHECK(b.n == 1);\n  return 0;\n}\n",
    mode=BOTH)

H("plain_member", "struct widget;\nstruct handle {\n  struct widget *in;\n};\n\n"
  "void handle_keep(struct handle *h)\n    CERASTES_REQUIRES(cerastes_owns(*h))\n    CERASTES_ENSURES(cerastes_owns(*h));\n")
pos("plain_member", "a header's contract owns a header structure whose plain pointer member points to a structure of this file",
    "#include <stddef.h>\n" + pinc("plain_member") + "\nstruct widget {\n  int n;\n};\n\nvoid handle_keep(struct handle *h)\n{\n  (void)h;\n}\n\n"
    "int main(void)\n{\n  struct handle h = {NULL};\n  handle_keep(&h);\n  return 0;\n}\n",
    mode=BOTH)

H("uncovered_member", "struct widget;\nstruct handle {\n  struct widget *in CERASTES_OWNING;\n};\n\n"
  "void handle_pass(struct handle *h)\n    CERASTES_REQUIRES(h != nullptr);\n")
pos("uncovered_member", "an `owning` member to a structure of this file that no atom and no marker of the header's contracts covers",
    "#include <stddef.h>\n" + pinc("uncovered_member") + "\nstruct widget {\n  int n;\n};\n\nvoid pass_on(struct handle *h)\n"
    "    CERASTES_REQUIRES(cerastes_live(h) && h != nullptr)\n    CERASTES_ENSURES(cerastes_live(h))\n{\n  handle_pass(h);\n}\n\n"
    "int main(void)\n{\n  struct handle h = {NULL};\n  pass_on(&h);\n  return 0;\n}\n",
    mode=BOTH)

H("member_own_contract", "struct widget;\nstruct handle {\n  struct widget *in CERASTES_OWNING;\n};\n")
pos("member_own_contract", "a header's `owning` member to a structure of this file, reached by this file's own contract: its own (items 27 and 29)",
    pinc("member_own_contract") + "\nstruct widget {\n  int n;\n  int m;\n};\n\nvoid handle_set(struct handle *h)\n"
    "    CERASTES_REQUIRES(cerastes_owns(*h) && h->in != nullptr)\n    CERASTES_ENSURES(cerastes_owns(*h) && h->in == cerastes_old(h->in))\n"
    "{\n  struct widget *p = h->in;\n  p->m = 1;\n}\n",
    mode=BOTH)

pos("callback_header", "question 745's use: a callback type owns the structure that it is a member of, all in one header",
    pinc("callback") + "\nint main(void)\n{\n  return 0;\n}\n")
H("callback", "struct node;\ntypedef void node_fn(struct node *n)\n    CERASTES_REQUIRES(cerastes_owns(*n))\n    CERASTES_ENSURES(cerastes_owns(*n));\n\n"
  "struct node {\n  int value;\n  node_fn *visit;\n};\n\nstatic inline void node_run(struct node *n)\n    CERASTES_REQUIRES(cerastes_owns(*n))\n"
  "    CERASTES_ENSURES(cerastes_owns(*n) && n->visit == cerastes_old(n->visit))\n{\n  n->value = 1;\n}\n")
POS[-1]["src"] = (pinc("callback") + "\nstatic void set_two(struct node *n)\n    CERASTES_REQUIRES(cerastes_owns(*n))\n"
    "    CERASTES_ENSURES(cerastes_owns(*n))\n{\n  n->value = 2;\n}\n\nint main(void)\n{\n  struct node v = {0, set_two};\n"
    "  node_run(&v);\n  CERASTES_CHECK(v.visit == set_two);\n  return 0;\n}\n")
POS[-1]["c_only"] = NO_COMPLETE_CPP

pos("callback_own", "the same all in one .c file: this file's own contract type owns its own structure",
    "#include <cerastes.h>\n" + pinc("any") + "\nint any_value(void)\n{\n  return 1;\n}\n\nstruct node;\ntypedef void node_fn(struct node *n)\n    CERASTES_REQUIRES(cerastes_owns(*n))\n"
    "    CERASTES_ENSURES(cerastes_owns(*n));\n\nstruct node {\n  int value;\n  node_fn *visit;\n};\n\nstatic void set_two(struct node *n)\n"
    "    CERASTES_REQUIRES(cerastes_owns(*n))\n    CERASTES_ENSURES(cerastes_owns(*n))\n{\n  n->value = 2;\n}\n\n"
    "int main(void)\n{\n  [[maybe_unused]] struct node v = {0, set_two};\n  CERASTES_CHECK(v.visit == set_two);\n  return 0;\n}\n",
    c_only=NO_COMPLETE_CPP)


# ---------------------------------------------------------------- Audit H2, B1: a structure by value in a header's signature
BV_B = "struct widget {\n  long a;\n  long b;\n};\n"
BV_B_MAIN = ("\nint main(void)\n{\n  struct widget v = {5, 6};\n  int x = %s;\n  CERASTES_CHECK(x == 3);\n"
             "  return x == 3 ? 0 : 1;\n}\n")
BIG = f"struct widget {{  {MARK}\n  long a, b, c, d, e;\n}};\n"
SMALL = "struct widget {\n  int n;\n};\n"
MAKE_BODY = "  struct widget v = {k, k, k, k, k};\n  return v;\n}\n"

H("by_value_param", "struct widget;\n\nint widget_take(struct widget v, int k)\n    CERASTES_REQUIRES(0 <= k)\n"
  "    CERASTES_ENSURES(r, r == k);\n")
neg("by_value_param", "a header's signature passes by value a structure that this file defines: the two files pass it in different ways",
    a=inc("by_value_param") + f"\nstruct widget {{  {MARK}\n  int a;\n}};\n\nint widget_take(struct widget v, int k)\n{{\n  return k;\n}}\n",
    b=inc("by_value_param") + "\n" + BV_B + BV_B_MAIN % "widget_take(v, 3)", twin=None)

H("by_value_result", "struct widget;\n\nstruct widget widget_make(int k)\n    CERASTES_REQUIRES(0 <= k);\n")
neg("by_value_result", "a header's signature returns by value a structure that this file defines: its size says where the result is written",
    a=inc("by_value_result") + "\n" + BIG + "\nstruct widget widget_make(int k)\n{\n" + MAKE_BODY,
    b=inc("by_value_result") + "\n" + SMALL + "\nint main(void)\n{\n  struct widget v = widget_make(3);\n"
      "  [[maybe_unused]] int x = v.n;\n  return 0;\n}\n")

H("by_value_type", "struct widget;\n\ntypedef int widget_take_fn(struct widget v, int k)\n    CERASTES_REQUIRES(0 <= k)\n"
  "    CERASTES_ENSURES(r, r == k);\n\nwidget_take_fn *widget_taker(void)\n    CERASTES_ENSURES(r, r != nullptr);\n")
neg("by_value_type", "a header's contract type passes by value a structure that this file defines",
    a=inc("by_value_type") + f"\nstruct widget {{  {MARK}\n  int a;\n}};\n\nstatic int take(struct widget v, int k)\n"
      "    CERASTES_REQUIRES(0 <= k)\n    CERASTES_ENSURES(r, r == k)\n{\n  return k;\n}\n\nwidget_take_fn *widget_taker(void)\n"
      "{\n  return take;\n}\n",
    b=inc("by_value_type") + "\n" + BV_B + "\nint main(void)\n{\n  struct widget v = {5, 6};\n  widget_take_fn *f = widget_taker();\n"
      "  int x = f(v, 3);\n  CERASTES_CHECK(x == 3);\n  return x == 3 ? 0 : 1;\n}\n")

H("by_value_class", "struct widget;\n\nint widget_take(widget v, int k)\n    CERASTES_ENSURES(r, r == k);\n")
neg("by_value_class", "C++: a header's signature passes by value a class that this file defines", ext="cpp", mode="c++20",
    a=inc("by_value_class") + f"\nstruct widget {{  {MARK}\n  int a;\n}};\n\nint widget_take(widget v, int k)\n{{\n  return k;\n}}\n",
    b=inc("by_value_class") + "\n" + BV_B + "\nint main()\n{\n  widget v = {5, 6};\n  int x = widget_take(v, 3);\n"
      "  CERASTES_CHECK(x == 3);\n  return x == 3 ? 0 : 1;\n}\n")

H("by_value_member", "struct widget;\nstruct widget_ops {\n  struct widget (*make)(int k);\n};\n\n"
  "void ops_fill(struct widget_ops *o)\n    CERASTES_REQUIRES(cerastes_owns(*o))\n"
  "    CERASTES_ENSURES(cerastes_owns(*o) && o->make != nullptr);\n")
neg("by_value_member", "a function pointer member of a header's structure returns by value a structure that this file defines",
    a=inc("by_value_member") + "\n" + BIG + "\nstatic struct widget make_five(int k)\n{\n" + MAKE_BODY +
      "\nvoid ops_fill(struct widget_ops *o)\n{\n  o->make = make_five;\n}\n",
    b=inc("by_value_member") + "\n" + SMALL + "\nstatic struct widget make_one(int k)\n{\n  struct widget v = {k};\n  return v;\n}\n"
      "\nint main(void)\n{\n  struct widget_ops o = {make_one};\n  ops_fill(&o);\n  struct widget v = o.make(3);\n"
      "  [[maybe_unused]] int x = v.n;\n  return 0;\n}\n")

# ---------------------------------------------------------------- Audit H2, B2: a parameter's row bound given by this file
def put_contract(sig, count="n"):
    return (f"{sig}\n    CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns_range(p, {count}))\n"
            f"    CERASTES_ENSURES(cerastes_owns_range(p, {count}));\n")

ROW_CALL = "\nint main(void)\n{\n  int m%s = %s;\n  %s;\n  return 0;\n}\n"
ROW_C = "a row whose bound a parameter's redeclaration gives is C's composite type: C++ makes it another function"

H("row_unsized", put_contract("void put(int (*p)[], int n)"))
ROW_UNSIZED_DEF = (inc("row_unsized") + f"\nvoid put(int (*p)[5], int n)  {MARK}\n{{\n  if (n > 0)\n  {{\n    p[0][4] = 1;\n  }}\n}}\n")
ROW_UNSIZED_CALL = (inc("row_unsized") + f"\nvoid put(int (*p)[2], int n);  {MARK}\n" +
                    ROW_CALL % ("[2][2]", "{{0, 0}, {0, 0}}", "put(m, 1)"))
neg("row_unsized", "the header's parameter is `int (*p)[]` and this file's definition gives the row its bound", c_only=ROW_C,
    a=ROW_UNSIZED_DEF, b=ROW_UNSIZED_CALL)
neg("row_caller", "the header's parameter is `int (*p)[]` and this file, a caller, redeclares the function with a bound", c_only=ROW_C,
    a=ROW_UNSIZED_CALL, b=ROW_UNSIZED_DEF)

H("row_vla", put_contract("void put(int n, int (*p)[n])", "1"))
neg("row_vla", "the header's row is `int (*p)[n]` and this file's definition gives it a constant bound", c_only=ROW_C,
    a=inc("row_vla") + f"\nvoid put(int n, int (*p)[5])  {MARK}\n{{\n  p[0][4] = 1;\n}}\n",
    b=inc("row_vla") + "\nvoid put(int n, int (*p)[2]);\n" + ROW_CALL % ("[1][2]", "{{0, 0}}", "put(2, m)"))

H("row_nested", put_contract("void put(int (*p)[][3], int n)"))
neg("row_nested", "the header's parameter is `int (*p)[][3]`: the bound that this file gives is the outer row's", c_only=ROW_C,
    a=inc("row_nested") + f"\nvoid put(int (*p)[4][3], int n)  {MARK}\n{{\n  if (n > 0)\n  {{\n    p[0][3][2] = 1;\n  }}\n}}\n",
    b=inc("row_nested") + "\nvoid put(int (*p)[2][3], int n);\n" +
      ROW_CALL % ("[1][2][3]", "{{{0, 0, 0}, {0, 0, 0}}}", "put(m, 1)"))

H("row_bound", put_contract("void put(int (*p)[5], int n)"))
pos("row_bound", "the header writes the row's bound itself: the way out of the four row tests",
    pinc("row_bound") + "\nvoid put(int (*p)[5], int n)\n{\n  if (n > 0)\n  {\n    p[0][4] = 1;\n  }\n}\n" +
    ROW_CALL % ("[2][5]", "{{0}, {0}}", "put(m, 2)"), mode=BOTH)

# ---------------------------------------------------------------- Audit H2, S1: a pointer's own cell holds no completed type
H("out_pointer", "struct widget;\n\nint widget_open(struct widget **out)\n    CERASTES_REQUIRES(cerastes_owns(*out))\n"
  "    CERASTES_ENSURES(cerastes_owns(*out));\n")
pos("out_pointer", "an out parameter over an opaque structure that this file defines: the header's atom owns the pointer's own cell",
    "#include <stddef.h>\n" + pinc("out_pointer") + "\nstruct widget {\n  int n;\n};\n\nint widget_open(struct widget **out)\n{\n"
    "  *out = NULL;\n  return 0;\n}\n\nint main(void)\n{\n  struct widget *p = NULL;\n  [[maybe_unused]] int got = widget_open(&p);\n"
    "  return 0;\n}\n", mode=BOTH)

H("member_cell", "struct widget;\nstruct node {\n  struct widget *payload;\n};\n\nvoid node_clear(struct node *n)\n"
  "    CERASTES_REQUIRES(cerastes_owns(n->payload))\n    CERASTES_ENSURES(cerastes_owns(n->payload));\n")
pos("member_cell", "a header's structure with a plain pointer member to a structure of this file, the member owned as a cell",
    "#include <stddef.h>\n" + pinc("member_cell") + "\nstruct widget {\n  int n;\n};\n\nvoid node_clear(struct node *n)\n{\n"
    "  n->payload = NULL;\n}\n\nint main(void)\n{\n  struct widget w = {0};\n  struct node v = {&w};\n  node_clear(&v);\n"
    "  return 0;\n}\n", mode=BOTH)

# ================================================================ `error` twins: tests/memory asks one for each positive
# positive -> (category, the text to replace, what replaces it, what the twin pins)
WRONG = {
    "opaque": ("check", "CERASTES_CHECK(got == 1);", f"CERASTES_CHECK(got == 2);  {MARK}",
               "the header's postcondition gives 1: the caller's check is off by one"),
    "private": ("precondition", "widget_set(&v, 1);", f"widget_set(&v, -1);  {MARK}",
                "the header's precondition `0 <= k` is violated by one"),
    "extern_scalar": ("check", "own_text_counter = own_text_counter + 1;",
                      f"own_text_counter = own_text_counter + 1;\n  CERASTES_CHECK(own_text_counter < 10);  {MARK}",
                      "`own_text_counter < 10` held before the increment, not after it"),
    "owned_macro": ("check", "w->n = 1;", f"w->n = 1;\n  CERASTES_CHECK(w->n == 2);  {MARK}",
                    "the check of the member that this body has just written is off by one"),
    "own_contract": ("check", "CERASTES_CHECK(b.n == 1);", f"CERASTES_CHECK(b.n == 2);  {MARK}",
                     "`box_bump` adds one to `b.n`: the check is off by one"),
    "plain_member": ("check", "(void)h;", f"h->in = NULL;\n  CERASTES_CHECK(h->in != NULL);  {MARK}",
                     "the check of the member that this body has just written is inverted"),
    "uncovered_member": ("precondition", "pass_on(&h);", f"pass_on(&h);\n  handle_pass(NULL);  {MARK}",
                         "the header's precondition `h != nullptr` is violated"),
    "member_own_contract": ("null-dereference", "cerastes_owns(*h) && h->in != nullptr)\n", "cerastes_owns(*h))\n",
                            "`h->in != nullptr` dropped from the precondition: the body writes through a pointer that may be null"),
    "callback_header": ("check", "CERASTES_CHECK(v.visit == set_two);", f"CERASTES_CHECK(v.value == 1);  {MARK}",
                        "`node_run`'s contract keeps the member `visit` and says nothing of `value`"),
    "callback_own": ("check", "CERASTES_CHECK(v.visit == set_two);", f"CERASTES_CHECK(v.visit != set_two);  {MARK}",
                     "the check of the stored callback is inverted"),
    "row_bound": ("permission", "put(m, 2);", f"put(m, 3);  {MARK}",
                  "one row more than `m` has: the header's `cerastes_owns_range(p, n)` is not satisfied"),
    "out_pointer": ("check", "*out = NULL;", f"*out = NULL;\n  CERASTES_CHECK(*out != NULL);  {MARK}",
                    "the check of the pointer that this body has just written through `out` is inverted"),
    "member_cell": ("check", "n->payload = NULL;", f"n->payload = NULL;\n  CERASTES_CHECK(n->payload != NULL);  {MARK}",
                    "the check of the member that this body has just written is inverted"),
    "noreturn_written": ("postcondition", "if (x < 0)", "if (x < -1)",
                         "off by one: `-1` now passes the call that never returns and breaks `r >= 0`"),
    "by_value_header": ("check", "CERASTES_CHECK(v.n == 3);", f"CERASTES_CHECK(v.n == 4);  {MARK}",
                        "the callee has its own copy of the structure: the check of the caller's member is off by one"),
    "function_types": ("check", "CERASTES_CHECK(v.n == 3);", f"CERASTES_CHECK(v.n == 4);  {MARK}",
                       "each callee has its own copy of the structure: the check of the caller's member is off by one"),
    "enumeration_in_header": ("check", "CERASTES_CHECK(got == 2);", f"CERASTES_CHECK(got == 1);  {MARK}",
                              "`mode_set` leaves `B`, whose code is 2: the check names the other enumerator's"),
    "enumeration_fixed_base": ("check", "CERASTES_CHECK(k != 0);", f"CERASTES_CHECK(k != 3);  {MARK}",
                               "a fixed base's values are its base type's: the range of the enumerators may not be assumed"),
    "redeclared_same": ("check", "CERASTES_CHECK(all == 14);", f"CERASTES_CHECK(all == 13);  {MARK}",
                        "`sum(6, 8)` is 14 by the header's contracts: the check is off by one"),
    "enumeration_scoped": ("check", "CERASTES_CHECK(k != 0);", f"CERASTES_CHECK(k != 3);  {MARK}",
                           "a scoped enumeration's values are those of `int`: the range of the enumerators may not be assumed"),
    "redeclared_two_headers": ("precondition", "twice(3);", f"twice(101);  {MARK}",
                               "off by one over the header's `x <= 100`"),
    "redeclared_nodiscard": ("check", "CERASTES_CHECK(down == 1);", f"CERASTES_CHECK(down == 2);  {MARK}",
                             "up and down again is the start: the check is off by one"),
    "redeclared_constexpr": ("precondition", "limit_twice(own_text_limit);", f"limit_twice(own_text_limit + 98);  {MARK}",
                             "off by one over the header's `x <= 100`: the constant is 3"),
    "unnamed_parameter_typedef": ("check", "CERASTES_CHECK(one == 1);", f"CERASTES_CHECK(one == 2);  {MARK}",
                                  "`count(eat, any_id(1))` returns 1: the check is off by one"),
    "unnamed_parameter": ("check", "CERASTES_CHECK(one == 1 && two == 2);", f"CERASTES_CHECK(one == 1 && two == 3);  {MARK}",
                          "`by_declarator(eat, 2)` returns 2: the check is off by one"),
    "unnamed_parameter_alias": ("check", "CERASTES_CHECK(one == 1);", f"CERASTES_CHECK(one == 2);  {MARK}",
                                "`by_name(eat, 1)` returns 1: the check is off by one"),
}
# the line that the dropped conjunct's error is at
WRONG_MARK = {"member_own_contract": ("p->m = 1;", f"p->m = 1;  {MARK}"),
              "noreturn_written": ("return x;", f"return x;  {MARK}")}


def wrong_file(e, category, old, new, pins):
    src = e["src"].replace('#include "headers/', '#include "../headers/')
    assert src.count(old) == 1, (e["name"], old)
    src = src.replace(old, new)
    if e["name"] in WRONG_MARK:
        o, n = WRONG_MARK[e["name"]]
        assert src.count(o) == 1, (e["name"], o)
        src = src.replace(o, n)
    head = [f"// expect: error {category} @ L0", f"// mode: {e['mode']}"]
    if e["c_only"]:
        head.append(f"// c-only: {e['c_only']}")
    head.append(f"// twin: tests/memory/{base_name(e['name'])}.{e['ext']}")
    head.append(f"// Pins: question 1718 (record 0076, \"Amended by S18\", item 27): {pins}")
    marked = lines_marked(src)
    assert len(marked) == 1, (e["name"], marked)
    head[0] = f"// expect: error {category} @ L{marked[0] + len(head)}"
    return "\n".join(head) + "\n" + src

# ---------------------------------------------------------------- `_Noreturn` added to a header's function (edg-backend-4, report 2, point 2)
NORETURN_ONLY = "`_Noreturn` is C's keyword"
header("own_text_noreturn_added.h", ATTR + "\nvoid widget_stop(int x)\n    CERASTES_REQUIRES(x >= 0);\n")
neg("noreturn_added", "this file declares a header's function again with `_Noreturn`: its calls would take it never to return, "
    "while the file that defines it proves a function that does", c_only=NORETURN_ONLY,
    a=f'#include "../headers/own_text_noreturn_added.h"\n\n_Noreturn void widget_stop(int x);  {MARK}\n\n'
      "int main(void)\n{\n  widget_stop(1);\n  CERASTES_CHECK(1 == 0);\n  return 0;\n}\n",
    b='#include "../headers/own_text_noreturn_added.h"\n\nvoid widget_stop(int x)\n{\n  (void)x;\n}\n')

header("own_text_noreturn_written.h", ATTR + "\n_Noreturn void stop_with(int code)\n    CERASTES_REQUIRES(code == 1);\n")
pos("noreturn_written", "the header itself writes `_Noreturn`: the way out, and every file's calls take the function never to return",
    '#include <stdlib.h>\n#include "headers/own_text_noreturn_written.h"\n\n_Noreturn void stop_with(int code)\n{\n  exit(code);\n}\n\n'
    "static int checked(int x)\n    CERASTES_ENSURES(r, r >= 0)\n{\n  if (x < 0)\n  {\n    stop_with(1);\n  }\n  return x;\n}\n\n"
    "int main(void)\n{\n  [[maybe_unused]] int v = checked(3);\n  CERASTES_CHECK(v >= 0);\n  return 0;\n}\n", c_only=NORETURN_ONLY)


# ---------------------------------------------------------------- Re-read H2-R: a header's `noreturn` is a contract (R1), and one that
# only this file writes (R2, R3)
STDLIB_BELOW = "#include <stdlib.h>\n"
DIE_A = (f"struct widget {{  {MARK}\n  long a;\n  long b;\n  bool c;\n}};\n\n"
         "%svoid widget_die(struct widget v)\n{\n  long x = v.c;\n  CERASTES_CHECK(x == 0 || x == 1);\n"
         "  exit(x == 0 || x == 1 ? 0 : 1);\n}\n")
DIE_B = ("struct widget {\n  long a;\n  long b;\n  long c;\n};\n\nint main(void)\n{\n  struct widget v = {7, 7, 7};\n"
         "  widget_die(v);\n}\n")
NOT_CXX = "`_Noreturn` is C's keyword"

H("noreturn_param", "struct widget;\n\n_Noreturn void widget_die(struct widget v);\n")
neg("noreturn_param", "a header's `_Noreturn` function, without an annotation, takes by value a structure that this file defines",
    c_only=NOT_CXX, a=inc("noreturn_param") + STDLIB_BELOW + "\n" + DIE_A % "_Noreturn ",
    b=inc("noreturn_param") + "\n" + DIE_B)

H("noreturn_typedef", "struct widget;\ntypedef struct widget widget_value;\n\nvoid widget_die(widget_value v) __attribute__((noreturn));\n")
neg("noreturn_typedef", "the same with the GNU attribute, the structure behind a header's typedef",
    a=inc("noreturn_typedef") + STDLIB_BELOW + "\n" + DIE_A % "",
    b=inc("noreturn_typedef") + "\n" + DIE_B)

H("noreturn_class", "struct widget;\n\n[[noreturn]] void widget_die(widget v);\n")
neg("noreturn_class", "the same with C++'s `[[noreturn]]`", ext="cpp", mode="c++20",
    a=inc("noreturn_class") + STDLIB_BELOW + "\n" + DIE_A % "",
    b=inc("noreturn_class") + "\nstruct widget {\n  long a;\n  long b;\n  long c;\n};\n\nint main()\n{\n  widget v{7, 7, 7};\n"
      "  widget_die(v);\n}\n")

H("noreturn_member", "struct widget;\nstruct widget_ops {\n  int (*take)(struct widget v, int k);\n};\n\n"
  "_Noreturn void ops_run(struct widget_ops *o);\n")
neg("noreturn_member", "a function type behind a member of the header's structure takes the structure by value, reached from a "
    "`_Noreturn` function without an annotation", c_only=NOT_CXX,
    a=inc("noreturn_member") + STDLIB_BELOW + f"\nstruct widget {{  {MARK}\n  long a;\n}};\n\n"
      "_Noreturn void ops_run(struct widget_ops *o)\n{\n  exit(0);\n}\n",
    b=inc("noreturn_member") + "#include <stddef.h>\n\nstruct widget {\n  int a;\n};\n\nint main(void)\n{\n"
      "  struct widget_ops o = {NULL};\n  ops_run(&o);\n}\n")

header("own_text_noreturn_no_contract.h", ATTR + "\nvoid widget_halt(int x);\n")
neg("noreturn_no_contract", "this file declares a header's function that has no contract again with `_Noreturn`: its calls would "
    "take it never to return, while the file that defines it returns", c_only=NOT_CXX,
    a=f'#include "../headers/own_text_noreturn_no_contract.h"\n\n_Noreturn void widget_halt(int x);  {MARK}\n\n'
      "int main(void)\n{\n  widget_halt(1);\n  CERASTES_CHECK(1 == 0);\n  return 0;\n}\n",
    b='#include "../headers/own_text_noreturn_no_contract.h"\n\nvoid widget_halt(int x)\n{\n  (void)x;\n}\n')

header("own_text_noreturn_own_definition.h", ATTR + "\nvoid widget_quit(int x)\n    CERASTES_REQUIRES(x >= 0);\n")
neg("noreturn_own_definition", "this file's own definition of a header's function says `_Noreturn` and the header does not: the "
    "other files read the header", c_only=NOT_CXX,
    a=f'#include "../headers/own_text_noreturn_own_definition.h"\n#include <stdlib.h>\n\n_Noreturn void widget_quit(int x)  {MARK}\n'
      "{\n  (void)x;\n  abort();\n}\n",
    b='#include "../headers/own_text_noreturn_own_definition.h"\n\nint main(void)\n{\n  widget_quit(1);\n  return 0;\n}\n')

H("by_value_header", "struct widget {\n  int n;\n};\n\nint widget_get(struct widget v);\n")
pos("by_value_header", "a header's function without a contract takes by value a structure that the header defines",
    pinc("by_value_header") + "\nint widget_get(struct widget v)\n{\n  return v.n;\n}\n\nint main(void)\n{\n  struct widget v = {3};\n"
    "  [[maybe_unused]] int got = widget_get(v);\n  CERASTES_CHECK(v.n == 3);\n  return 0;\n}\n", mode=BOTH)


# ---------------------------------------------------------------- Re-read H2-R2: a plain function type that a header's variable, member or
# typedef holds is a contract without an annotation (the empty one)
HOOK_A = (f"struct widget {{  {MARK}\n  long a;\n  long b;\n  bool c;\n}};\n\n"
          "static void mine(struct widget v)\n{\n  long x = v.c;\n  CERASTES_CHECK(x == 0 || x == 1);\n"
          "  if (x != 0 && x != 1)\n  {\n    exit(3);\n  }\n}\n\n")
HOOK_B = "struct widget {\n  long a;\n  long b;\n  long c;\n};\n\n"
HOOK_V = "  struct widget v = {7, 7, 7};\n"

H("pointer_variable", "struct widget;\n\ninline void (*own_text_widget_hook)(widget v) = nullptr;\n")
HOOK_SET = ("void hook_set(void)\n    CERASTES_REQUIRES(cerastes_owns(own_text_widget_hook))\n"
            "    CERASTES_ENSURES(cerastes_owns(own_text_widget_hook) && own_text_widget_hook != nullptr)")
neg("pointer_variable", "a header's variable holds a function type that passes by value a structure this file defines",
    ext="cpp", mode="c++20",
    a=inc("pointer_variable") + STDLIB_BELOW + "\n" + HOOK_A + HOOK_SET + "\n{\n  own_text_widget_hook = mine;\n}\n",
    b=inc("pointer_variable") + "\n" + HOOK_B + HOOK_SET + ";\n\nint main()\n{\n  hook_set();\n" + HOOK_V +
      "  own_text_widget_hook(v);\n  return 0;\n}\n")

H("pointer_member", "struct widget;\nstruct widget_ops {\n  void (*f)(struct widget v);\n};\n")
OPS_SET = ("void ops_set(struct widget_ops *o)\n    CERASTES_REQUIRES(cerastes_owns(o->f))\n"
           "    CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr)")
neg("pointer_member", "a member of a header's structure holds a function type that passes by value a structure this file defines",
    a=inc("pointer_member") + STDLIB_BELOW + "\n" + HOOK_A + OPS_SET + "\n{\n  o->f = mine;\n}\n",
    b=inc("pointer_member") + "\n" + HOOK_B + OPS_SET + ";\n\nint main(void)\n{\n  struct widget_ops o = {nullptr};\n"
      "  ops_set(&o);\n" + HOOK_V + "  o.f(v);\n  return 0;\n}\n")

H("function_typedef", "struct widget;\ntypedef void widget_fn(struct widget v);\n")
PICK = "widget_fn *widget_pick(void)\n    CERASTES_ENSURES(r, r != nullptr)"
neg("function_typedef", "a header's typedef of a function type that passes by value a structure this file defines",
    a=inc("function_typedef") + STDLIB_BELOW + "\n" + HOOK_A + PICK + "\n{\n  return mine;\n}\n",
    b=inc("function_typedef") + "\n" + HOOK_B + PICK + ";\n\nint main(void)\n{\n  widget_fn *f = widget_pick();\n" + HOOK_V +
      "  f(v);\n  return 0;\n}\n")

H("function_types", "struct widget {\n  int n;\n};\n\ntypedef int widget_fn(struct widget v);\n\n"
  "struct widget_ops {\n  int (*get)(struct widget v);\n};\n\nextern int (*own_text_widget_hook)(struct widget v);\n")
pos("function_types", "a function type held by a header's typedef, member and variable passes by value a structure that the header "
    "defines: the way out of the three refusals",
    pinc("function_types") + "\nint (*own_text_widget_hook)(struct widget v);\n\nstatic int widget_n(struct widget v)\n{\n"
    "  return v.n;\n}\n\nint main(void)\n{\n  struct widget v = {3};\n  widget_fn *f = widget_n;\n  struct widget_ops o = {widget_n};\n"
    "  own_text_widget_hook = widget_n;\n  [[maybe_unused]] int by_type = f(v);\n  [[maybe_unused]] int by_member = o.get(v);\n"
    "  [[maybe_unused]] int by_variable = own_text_widget_hook(v);\n  CERASTES_CHECK(v.n == 3);\n  return 0;\n}\n", mode=BOTH)


# ---------------------------------------------------------------- Re-read H2-R3, B1: an enumeration without a fixed base that this file completes
def H4(name, body):
    header(f"own_text_{name}.h", ATTR + "\n" + body)


def inc4(name):
    return f'#include "../headers/own_text_{name}.h"\n'


def pinc4(name):
    return f'#include "headers/own_text_{name}.h"\n'


def sw(x):
    """A proof that leans on the value range of the enumeration of this file (record 0018 items 3 and 4)."""
    return (f"  int k = 0;\n  switch ({x})\n  {{\n    case A:\n      k = 1;\n      break;\n    case B:\n      k = 2;\n      break;\n  }}\n"
            "  CERASTES_CHECK(k != 0);\n  if (k == 0)\n  {\n    exit(3);\n  }\n")


ENUM_A = f"enum e {{ A = 0, B = 1 }};  {MARK}\n"
ENUM_Z = "enum e { X = 0, Y = 1, Z = 7 };\n"
ENUM_C = "`enum e;` without a fixed base is C's extension: C++ has no such declaration"
NOT_SAME_C = "C++ has no compatible types: `take(enum e)` there is another function than `take(unsigned)`"


def enum_neg(name, pins, decl, a_body, b_body, a_std=STDLIB, b_std=""):
    H4(f"enumeration_{name}", "enum e;\n" + decl)
    neg(f"enumeration_{name}", pins, c_only=ENUM_C,
        a=a_std + inc4(f"enumeration_{name}") + "\n" + ENUM_A + "\n" + a_body,
        b=b_std + inc4(f"enumeration_{name}") + "\n" + ENUM_Z + "\n" + b_body)


enum_neg("by_value_param", "a header's function takes by value an enumeration that this file completes: the callee assumes this file's range",
         "\nvoid mode_take(enum e v)\n    CERASTES_REQUIRES(true);\n",
         "void mode_take(enum e v)\n{\n" + sw("v") + "}\n",
         "int main(void)\n{\n  mode_take(Z);\n  return 0;\n}\n")

enum_neg("by_value_result", "a header's function returns by value an enumeration that this file completes: the caller assumes this file's range",
         "\nenum e mode_get(void)\n    CERASTES_REQUIRES(true);\n",
         "int main(void)\n{\n  enum e v = mode_get();\n" + sw("v") + "  return 0;\n}\n",
         "enum e mode_get(void)\n{\n  return Z;\n}\n")

enum_neg("member", "a function pointer member of a header's structure takes by value an enumeration that this file completes",
         "struct ops {\n  void (*f)(enum e v);\n};\n\nvoid ops_set(struct ops *o)\n    CERASTES_REQUIRES(cerastes_owns(o->f))\n"
         "    CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr);\n",
         "static void mine(enum e v)\n{\n" + sw("v") + "}\n\nvoid ops_set(struct ops *o)\n{\n  o->f = mine;\n}\n",
         "int main(void)\n{\n  struct ops o = {nullptr};\n  ops_set(&o);\n  o.f(Z);\n  return 0;\n}\n")

enum_neg("block", "a header's `cerastes_owns_block` over an enumeration that this file completes",
         "\nvoid mode_put(enum e *p)\n    CERASTES_REQUIRES(cerastes_owns_block(p));\n",
         "void mode_put(enum e *p)\n{\n" + sw("*p") + "  free(p);\n}\n",
         "int main(void)\n{\n  enum e *p = (enum e *)malloc(sizeof(enum e));\n  if (p == NULL)\n  {\n    return 0;\n  }\n"
         "  *p = Z;\n  mode_put(p);\n  return 0;\n}\n", b_std=STDLIB)

enum_neg("range", "a header's range atom over an enumeration that this file completes",
         "\nvoid mode_first(enum e *p, int n)\n    CERASTES_REQUIRES(n == 1 && cerastes_owns_range(p, n))\n"
         "    CERASTES_ENSURES(cerastes_owns_range(p, n));\n",
         "void mode_first(enum e *p, int n)\n{\n  (void)n;\n" + sw("p[0]") + "}\n",
         "int main(void)\n{\n  enum e v[1] = {Z};\n  mode_first(v, 1);\n  return 0;\n}\n")

H4("enumeration_in_header", "enum e { A = 0, B = 1 };\n\nint mode_code(enum e v)\n    CERASTES_ENSURES(r, r == (v == A ? 1 : 2));\n\n"
   "void mode_set(enum e *p)\n    CERASTES_REQUIRES(cerastes_owns(*p))\n    CERASTES_ENSURES(cerastes_owns(*p) && *p == B);\n")
pos("enumeration_in_header", "the header defines the enumeration and both sides use it, by value and behind a pointer: its range is the "
    "same in every file",
    pinc4("enumeration_in_header") + "\nint mode_code(enum e v)\n{\n  [[maybe_unused]] int k = 0;\n  switch (v)\n  {\n    case A:\n"
    "      k = 1;\n      break;\n    case B:\n      k = 2;\n      break;\n  }\n  CERASTES_CHECK(k != 0);\n  return v == A ? 1 : 2;\n}\n\n"
    "void mode_set(enum e *p)\n{\n  *p = B;\n}\n\nint main(void)\n{\n  enum e v = A;\n  mode_set(&v);\n"
    "  [[maybe_unused]] int got = mode_code(v);\n  CERASTES_CHECK(got == 2);\n  return 0;\n}\n", mode=BOTH)

H4("enumeration_fixed_base", "enum e : int;\n\nvoid mode_take(enum e v)\n    CERASTES_REQUIRES(true);\n\n"
   "void mode_keep(enum e *p)\n    CERASTES_REQUIRES(cerastes_owns(*p))\n    CERASTES_ENSURES(cerastes_owns(*p));\n")
pos("enumeration_fixed_base", "an enumeration with a fixed base, declared in the header and completed in this file: its range is its "
    "base's in every file, so it is no completed type",
    pinc4("enumeration_fixed_base") + "\nenum e : int { A = 0, B = 1 };\n\nvoid mode_take(enum e v)\n{\n  [[maybe_unused]] int k = 0;\n"
    "  switch (v)\n  {\n    case A:\n      k = 1;\n      break;\n    case B:\n      k = 2;\n      break;\n    default:\n      k = 3;\n"
    "      break;\n  }\n  CERASTES_CHECK(k != 0);\n}\n\nvoid mode_keep(enum e *p)\n{\n  (void)p;\n}\n\nint main(void)\n{\n  enum e v = B;\n"
    "  mode_take(v);\n  mode_keep(&v);\n  return 0;\n}\n", mode=BOTH)


# ---------------------------------------------------------------- Re-read H2-R3, B2: a second declaration of another, compatible type
def redeclared(name, pins, hdr, a_body, b_body):
    H4(f"redeclared_{name}", hdr)
    neg(f"redeclared_{name}", pins, c_only=NOT_SAME_C,
        a=STDLIB + inc4(f"redeclared_{name}") + "\n" + a_body,
        b=inc4(f"redeclared_{name}") + "\n" + b_body)


TAKE_A = f"void mode_take(enum e v)  {MARK}\n{{\n" + sw("v") + "}\n"
TAKE_B = "int main(void)\n{\n  mode_take(7U);\n  return 0;\n}\n"
ENUM_PLAIN = "enum e { A = 0, B = 1 };\n"

redeclared("enumeration", "the header's parameter is `unsigned` and this file defines the function with a compatible enumeration: "
           "it would read the header's contract over another range",
           "void mode_take(unsigned v)\n    CERASTES_REQUIRES(true);\n", ENUM_PLAIN + "\n" + TAKE_A, TAKE_B)

redeclared("enumeration_in_header", "the same with the enumeration in the header, so that no file completes anything",
           ENUM_PLAIN + "\nvoid mode_take(unsigned v)\n    CERASTES_REQUIRES(true);\n", TAKE_A, TAKE_B)

redeclared("enumeration_pointer", "the same behind a pointer that the header's contract owns",
           "void mode_put(unsigned *p)\n    CERASTES_REQUIRES(cerastes_owns(*p))\n    CERASTES_ENSURES(cerastes_owns(*p));\n",
           ENUM_PLAIN + f"\nvoid mode_put(enum e *p)  {MARK}\n{{\n" + sw("*p") + "}\n",
           "int main(void)\n{\n  unsigned v = 7U;\n  mode_put(&v);\n  return 0;\n}\n")

redeclared("variable", "this file defines a header's `unsigned` variable as a compatible enumeration, which the header's contract owns; "
           "C's two definitions link only with -fcommon, so this is a pin of the rule's clause for variables",
           "extern unsigned own_text_mode;\n\nvoid mode_check(void)\n    CERASTES_REQUIRES(cerastes_owns(own_text_mode))\n"
           "    CERASTES_ENSURES(cerastes_owns(own_text_mode));\n",
           ENUM_PLAIN + f"\nenum e own_text_mode = A;  {MARK}\n\nvoid mode_check(void)\n{{\n" + sw("own_text_mode") + "}\n",
           "unsigned own_text_mode;\n\nint main(void)\n{\n  own_text_mode = 7U;\n  mode_check();\n  return 0;\n}\n")

H4("redeclared_same", "#include <stddef.h>\n\ntypedef int own_text_count;\n\nint head_of(int a[])\n    CERASTES_REQUIRES(cerastes_reads(*a))\n"
   "    CERASTES_ENSURES(cerastes_reads(*a))\n    CERASTES_ENSURES(r, r == *a);\n\nint twice(int x)\n"
   "    CERASTES_REQUIRES(0 <= x && x <= 100)\n    CERASTES_ENSURES(r, r == x + x);\n\nown_text_count next_count(own_text_count n)\n"
   "    CERASTES_REQUIRES(0 <= n && n < 100)\n    CERASTES_ENSURES(r, r == n + 1);\n\nint plus_one(int n)\n"
   "    CERASTES_REQUIRES(0 <= n && n < 100)\n    CERASTES_ENSURES(r, r == n + 1);\n\nint sum(int first, int second)\n"
   "    CERASTES_REQUIRES(0 <= first && first <= 100 && 0 <= second && second <= 100)\n"
   "    CERASTES_ENSURES(r, r == first + second);\n\nvoid grid_keep(int m[][3]);\n\nint none();\n\n"
   "unsigned long next_size(size_t n)\n    CERASTES_REQUIRES(n < 100)\n    CERASTES_ENSURES(r, r == n + 1);\n\n"
   "void run(void (*cb)(int))\n    CERASTES_REQUIRES(cb != nullptr);\n\nvoid note(int, int);\n\nextern int own_text_table[];\n")
pos("redeclared_same", "a header's functions declared and defined again with the same type in every ordinary way: `int *` for `int a[]`, "
    "`const` on the parameter itself in the definition, also inside a nested function type, a typedef on one side, `size_t` and "
    "`unsigned long`, `int (*)[3]` for `int [][3]`, `f(void)` for `f()`, other or missing parameter names; and the header's array "
    "of unknown bound, which this file gives a bound and no contract names",
    pinc4("redeclared_same") + "\ntypedef int count_t;\n\nint own_text_table[2];\n\nint twice(int y);\n\n"
    "int head_of(int *a)\n{\n  return *a;\n}\n\nint twice(const int x)\n{\n  return x + x;\n}\n\n"
    "int next_count(int n)\n{\n  return n + 1;\n}\n\ncount_t plus_one(count_t n)\n{\n  return n + 1;\n}\n\n"
    "int sum(int x, int y)\n{\n  return x + y;\n}\n\nvoid grid_keep([[maybe_unused]] int (*m)[3])\n{\n}\n\n"
    "int none(void)\n{\n  return 0;\n}\n\nsize_t next_size(unsigned long n)\n{\n  return n + 1;\n}\n\n"
    "void run(void (*cb)(const int))\n{\n  cb(1);\n}\n\nvoid note(int first, int second)\n{\n  (void)first;\n  (void)second;\n}\n\n"
    "static void sink(int x)\n{\n  (void)x;\n}\n\nint main(void)\n{\n  int v = 3;\n  own_text_table[1] = v;\n"
    "  [[maybe_unused]] int head = head_of(&v);\n  [[maybe_unused]] int two = twice(head);\n"
    "  [[maybe_unused]] int next = next_count(two);\n  [[maybe_unused]] int more = plus_one(next);\n"
    "  [[maybe_unused]] int all = sum(two, more);\n  CERASTES_CHECK(all == 14);\n"
    "  int grid[2][3] = {{0}, {0}};\n  grid_keep(grid);\n  [[maybe_unused]] size_t big = next_size(7);\n  CERASTES_CHECK(big == 8);\n"
    "  run(sink);\n  note(none(), v);\n  return 0;\n}\n", mode=BOTH)

# ---------------------------------------------------------------- Re-read H2-R3, S1: a run without a header of the program is not touched
pos("unnamed_parameter", "no header of the program at all: an unnamed parameter of a definition has no position, and its function type "
    "passes this file's own structure by value",
    "#include <cerastes.h>\n\nstruct s {\n  int a;\n  int b;\n};\n\ntypedef void fn(struct s v);\n\n"
    "static int by_name(fn *, int k)\n    CERASTES_ENSURES(r, r == k)\n{\n  return k;\n}\n\n"
    "static int by_declarator(void (*)(struct s), int k)\n    CERASTES_ENSURES(r, r == k)\n{\n  return k;\n}\n\n"
    "static int plain(fn *, int k)\n{\n  return k;\n}\n\nstatic void eat(struct s)\n{\n}\n\n"
    "int main(void)\n{\n  [[maybe_unused]] int one = by_name(eat, 1);\n  [[maybe_unused]] int two = by_declarator(eat, 2);\n"
    "  (void)plain(eat, 3);\n  CERASTES_CHECK(one == 1 && two == 2);\n  return 0;\n}\n")

pos("unnamed_parameter_alias", "the same in C++ with an alias declaration and a class type",
    "#include <cerastes.h>\n\nstruct s {\n  int a;\n  int b;\n};\n\nusing fn = void(s v);\n\n"
    "static int by_name(fn *, int k)\n    CERASTES_ENSURES(r, r == k)\n{\n  return k;\n}\n\n"
    "static int plain(void (*)(s), int k)\n{\n  return k;\n}\n\nstatic void eat(s)\n{\n}\n\n"
    "int main()\n{\n  [[maybe_unused]] int one = by_name(eat, 1);\n  (void)plain(eat, 3);\n  CERASTES_CHECK(one == 1);\n  return 0;\n}\n",
    ext="cpp", mode="c++20")


H4("enumeration_scoped", "enum class mode;\n\nvoid mode_take(mode v)\n    CERASTES_REQUIRES(true);\n\n"
   "void mode_keep(mode *p)\n    CERASTES_REQUIRES(cerastes_owns(*p))\n    CERASTES_ENSURES(cerastes_owns(*p));\n")
pos("enumeration_scoped", "C++: a scoped enumeration declared in the header and defined in this file has the fixed type `int` without "
    "writing one, so it is no completed type",
    pinc4("enumeration_scoped") + "\nenum class mode { A = 0, B = 1 };\n\nvoid mode_take(mode v)\n{\n"
    "  [[maybe_unused]] int k = 0;\n  switch (v)\n  {\n    case mode::A:\n      k = 1;\n      break;\n    case mode::B:\n"
    "      k = 2;\n      break;\n    default:\n      k = 3;\n      break;\n  }\n  CERASTES_CHECK(k != 0);\n}\n\n"
    "void mode_keep(mode *p)\n{\n  (void)p;\n}\n\nint main()\n{\n  mode v = mode::B;\n  mode_take(v);\n  mode_keep(&v);\n"
    "  return 0;\n}\n", ext="cpp", mode="c++20")

TWO = ("enum e { A = 0, B = 1 };\n\nvoid mode_take(unsigned v)\n    CERASTES_REQUIRES(true);\n\nvoid mode_take(enum e v);\n")
redeclared("two_declarations", "the header declares the function twice, `unsigned` with the contract and then the compatible "
           "enumeration, and this file defines it with the second: it agrees with one declaration and not with every one",
           TWO, TAKE_A, TAKE_B)
redeclared("two_declarations_first", "the same header and this file's definition has the first declaration's type: it agrees with "
           "one declaration and not with every one (a pin: the empty body proves nothing wrong)",
           TWO, f"void mode_take(unsigned v)  {MARK}\n{{\n  (void)v;\n}}\n", TAKE_B)
NEG[-1]["b"] = None


# ---------------------------------------------------------------- rule (D) widened: two user headers of one unit that disagree
H4("redeclared_headers_disagree_unsigned", "unsigned mode_get(void)\n    CERASTES_REQUIRES(true);\n")
header("own_text_redeclared_headers_disagree_enum.h", "enum e { A = 0, B = 1 };\n\nenum e mode_get(void);\n")
neg("redeclared_headers_disagree", "two headers of one unit declare the function with different, compatible types; this file "
    "declares nothing and leans on the enumeration's range",
    c_only="C++ has no compatible types: the second declaration is its front end's error",
    a=STDLIB + inc4("redeclared_headers_disagree_enum") +
      f'#include "../headers/own_text_redeclared_headers_disagree_unsigned.h"  {MARK}\n\nint main(void)\n{{\n'
      "  enum e v = mode_get();\n" + sw("v") + "  return 0;\n}\n",
    b=inc4("redeclared_headers_disagree_unsigned") + "\nunsigned mode_get(void)\n{\n  return 7U;\n}\n")

H4("redeclared_two_headers_a", "extern int own_text_pair[];\n\nint twice(int x)\n    CERASTES_REQUIRES(0 <= x && x <= 100)\n    CERASTES_ENSURES(r, r == x + x);\n")
H4("redeclared_two_headers_b", "extern int own_text_pair[2];\n\nint twice(const int y);\n")
pos("redeclared_two_headers", "two headers declare one function with the same type, the second without a contract and with other "
    "names: they agree",
    pinc4("redeclared_two_headers_a") + pinc4("redeclared_two_headers_b") + "\nint own_text_pair[2];\n\nint twice(int x)\n{\n  return x + x;\n}\n\n"
    "int main(void)\n{\n  own_text_pair[1] = 3;\n  [[maybe_unused]] int got = twice(3);\n  CERASTES_CHECK(got == 6);\n  return 0;\n}\n", mode=BOTH)

H4("redeclared_nodiscard", "[[nodiscard]] int step_up(int n)\n    CERASTES_REQUIRES(0 <= n && n < 100)\n    CERASTES_ENSURES(r, r == n + 1);\n\n"
   "__attribute__((warn_unused_result)) int step_down(int n)\n    CERASTES_REQUIRES(0 < n && n <= 100)\n"
   "    CERASTES_ENSURES(r, r == n - 1);\n")
pos("redeclared_nodiscard", "`[[nodiscard]]` and `warn_unused_result` on the header's declarations only: attributes that change no type",
    pinc4("redeclared_nodiscard") + "\nint step_up(int n)\n{\n  return n + 1;\n}\n\nint step_down(int n)\n{\n  return n - 1;\n}\n\n"
    "int main(void)\n{\n  int up = step_up(1);\n  [[maybe_unused]] int down = step_down(up);\n  CERASTES_CHECK(down == 1);\n"
    "  return 0;\n}\n", mode=BOTH)

H4("redeclared_constexpr", "extern const int own_text_limit;\n\nint limit_twice(int x)\n    CERASTES_REQUIRES(0 <= x && x <= 100)\n"
   "    CERASTES_ENSURES(r, r == x + x);\n")
pos("redeclared_constexpr", "C++: the header declares `extern const int`, this file defines it `constexpr`: the variable's type is "
    "the same",
    pinc4("redeclared_constexpr") + "\nconstexpr int own_text_limit = 3;\n\nint limit_twice(int x)\n{\n  return x + x;\n}\n\n"
    "int main()\n{\n  [[maybe_unused]] int got = limit_twice(own_text_limit);\n  CERASTES_CHECK(got == 6);\n  return 0;\n}\n",
    ext="cpp", mode="c++20")

H4("unnamed_parameter_typedef", "int any_id(int x)\n    CERASTES_ENSURES(r, r == x);\n")
pos("unnamed_parameter_typedef", "with a header of the program: a typedef of this file has an unnamed parameter that takes this "
    "file's structure by value; it is this file's, not the header's",
    pinc4("unnamed_parameter_typedef") + "\nstruct s {\n  int a;\n  int b;\n};\n\ntypedef void fn(struct s);\n\n"
    "static void eat(struct s)\n{\n}\n\nstatic int count(fn *, int k)\n    CERASTES_ENSURES(r, r == k)\n{\n  return k;\n}\n\n"
    "int any_id(int x)\n{\n  return x;\n}\n\nint main(void)\n{\n  [[maybe_unused]] int one = count(eat, any_id(1));\n"
    "  CERASTES_CHECK(one == 1);\n  return 0;\n}\n", mode=BOTH)


# the widened rule (D): variables, and one header file that declares a function twice where this file declares nothing
H4("redeclared_headers_disagree_variable_unsigned", "extern unsigned own_text_level;\n")
header("own_text_redeclared_headers_disagree_variable_enum.h", "enum e { A = 0, B = 1 };\n\nextern enum e own_text_level;\n")
neg("redeclared_headers_disagree_variable", "two headers of one unit declare a variable with different, compatible types; this file "
    "defines it with the second header's type (a pin: nothing uses the variable)",
    c_only="C++ has no compatible types: the second declaration is its front end's error",
    a=inc4("redeclared_headers_disagree_variable_enum") +
      f'#include "../headers/own_text_redeclared_headers_disagree_variable_unsigned.h"  {MARK}\n\nunsigned own_text_level;\n\n'
      "int main(void)\n{\n  return 0;\n}\n")

H4("redeclared_header_twice", "enum e { A = 0, B = 1 };\n\nenum e mode_get(void)\n    CERASTES_REQUIRES(true);\n\nunsigned mode_get(void);\n")
neg("redeclared_header_twice", "one header declares a function twice with different, compatible types and this file declares nothing "
    "of it (a pin: every file reads the same header)",
    c_only="C++ has no compatible types: the second declaration is its front end's error",
    a=f'#include "../headers/own_text_redeclared_header_twice.h"  {MARK}\n\nint main(void)\n{{\n  return 0;\n}}\n')


def base_name(name):
    plain = {"noreturn_added", "noreturn_written", "noreturn_no_contract", "noreturn_own_definition"}
    if name in plain or name.startswith(("enumeration_", "redeclared_", "unnamed_parameter")):
        return f"own_text_{name}"
    return f"own_text_structure_{name}"

# positive -> the rejected test that names it in its `twin:` line
TWIN_OF = {
    "reads": "opaque", "typedef": "private", "array": "extern_scalar", "block": "owned_macro", "predicate_body": "own_contract",
    "contract_type": "callback_header", "live": "callback_own", "member": "plain_member", "member_deep": "uncovered_member", "global": "member_own_contract",
    "owns_all": "owned_macro",
    "by_value_param": "opaque", "by_value_result": "private", "by_value_type": "callback_header", "by_value_class": "opaque",
    "by_value_member": "plain_member", "row_unsized": "row_bound", "row_caller": "row_bound", "row_vla": "row_bound",
    "row_nested": "row_bound",
    # tests/memory asks a `twin:` line of every negative: the accepted neighbour of each
    "class": "owned_macro", "global_member": "member_own_contract", "owning_param": "uncovered_member",
    "owning_count_param": "uncovered_member", "owning_result": "private", "predicate": "private",
    "predicate_member": "own_contract", "range": "private", "noreturn_added": "noreturn_written",
    "noreturn_param": "by_value_header", "noreturn_typedef": "by_value_header", "noreturn_class": "by_value_header",
    "noreturn_member": "plain_member", "noreturn_no_contract": "noreturn_written", "noreturn_own_definition": "noreturn_written",
    "enumeration_by_value_param": "enumeration_in_header", "enumeration_by_value_result": "enumeration_in_header",
    "enumeration_member": "enumeration_fixed_base", "enumeration_block": "enumeration_fixed_base",
    "enumeration_range": "enumeration_in_header",
    "redeclared_enumeration": "redeclared_same", "redeclared_enumeration_in_header": "enumeration_in_header",
    "redeclared_enumeration_pointer": "redeclared_same",
    "redeclared_two_declarations": "redeclared_same", "redeclared_headers_disagree": "redeclared_two_headers",
    "redeclared_headers_disagree_variable": "redeclared_two_headers", "redeclared_header_twice": "redeclared_two_headers", "redeclared_two_declarations_first": "redeclared_same", "redeclared_variable": "redeclared_same",
    "pointer_variable": "function_types", "pointer_member": "function_types", "function_typedef": "function_types",
}


# ---------------------------------------------------------------- writing
def lines_marked(text):
    return [i + 1 for i, line in enumerate(text.split("\n")) if MARK in line]


def neg_file(e):
    lines = lines_marked(e["a"])
    head = [f"// expect: rejected {TAG} @ L0"] * len(lines)
    head.append(f"// mode: {e['mode']}")
    if e["c_only"]:
        head.append(f"// c-only: {e['c_only']}")
    if e["twin"]:
        head.append(f"// twin: {e['twin']}")
    head.append(f"// Pins: question 1718 (record 0076, \"Amended by S18\", item 27): {e['pins']}")
    off = len(head)
    for i, ln in enumerate(lines):
        head[i] = f"// expect: rejected {TAG} @ L{ln + off}"
    return "\n".join(head) + "\n" + e["a"]


def pos_file(e):
    head = ["// expect: verified", "// expect: native-ok", f"// mode: {e['mode']}"]
    if e["c_only"]:
        head.append(f"// c-only: {e['c_only']}")
    head.append(f"// Pins: question 1718 (record 0076, \"Amended by S18\", item 27): {e['pins']}")
    return "\n".join(head) + "\n" + e["src"]


def write(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "w") as f:
        f.write(text)


def main():
    for d in (DRAFT, PAIRS):
        if os.path.isdir(d):
            shutil.rmtree(d)
    # valid C and C++ (each was run in both on the base): both modes, no `c-only` line
    both = {"array", "block", "contract_type", "live", "member", "member_deep", "owning_count_param", "owning_param",
            "owning_result", "predicate", "predicate_body", "predicate_member", "range", "extern_scalar", "global", "global_member", "owns_all",
            "by_value_param", "by_value_result", "by_value_type", "by_value_member", "noreturn_typedef", "pointer_member", "function_typedef", "unnamed_parameter"}
    for e in NEG + POS:
        if e["name"] in both:
            e["mode"], e["c_only"] = BOTH, None
    names = {e["name"] for e in NEG}
    positives = {e["name"] for e in POS}
    assert set(TWIN_OF) == names and set(TWIN_OF.values()) <= positives and set(WRONG) == positives
    for e in NEG:
        if e["name"] in TWIN_OF:
            positive = next(p for p in POS if p["name"] == TWIN_OF[e["name"]])
            e["twin"] = f"tests/memory/{base_name(positive['name'])}.{positive['ext']}"
    for name, body in HEADERS.items():
        write(os.path.join(DRAFT, "headers", name), body)
    for e in NEG:
        write(os.path.join(DRAFT, "negative", f"{base_name(e['name'])}.{e['ext']}"), neg_file(e))
        if e["b"] is not None:
            write(os.path.join(PAIRS, "negative", f"{base_name(e['name'])}.{e['ext']}"),
                  f"// mode: {e['mode']}\n" + e["b"])
    shutil.copytree(os.path.join(DRAFT, "headers"), os.path.join(PAIRS, "headers"))
    for e in POS:
        write(os.path.join(DRAFT, f"{base_name(e['name'])}.{e['ext']}"), pos_file(e))
        write(os.path.join(DRAFT, "negative", f"{base_name(e['name'])}_wrong.{e['ext']}"), wrong_file(e, *WRONG[e["name"]]))
    print(len(NEG), "negatives,", len(POS), "positives,", len(HEADERS), "headers")


if __name__ == "__main__":
    main()
