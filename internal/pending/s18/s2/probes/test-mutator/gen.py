#!/usr/bin/env python3
"""gen.py: writes Part U's draft tests into S/drafts-u/tests/memory{,/negative}. Error lines come from `// <- here` markers (`<- here` = first mark,
`<- read` = second), so an expect line cannot drift from its line."""
from pathlib import Path
OUT = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/build/s18/s2/drafts-u/tests/memory")

INC = "#include <cerastes.h>\n#include <stdlib.h>\n\n"
NODE = """struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
"""
DISPOSE = """
void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}
"""
UNFOLD = """  CERASTES_UNFOLD(cerastes_owns_block(o));
  o->value = 3;
  CERASTES_FOLD(cerastes_owns_block(o));
"""
MALLOC_N = """  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 1;
"""

def head(name, params, extra=""):
    return (f"int {name}(struct node *o, struct node *p, {params})\n"
            "    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)\n"
            "    CERASTES_REQUIRES(p == NULL || cerastes_owns_block(p))\n"
            "    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))\n"
            "    CERASTES_ENSURES(r, p == NULL || cerastes_owns_block(p))\n"
            "{\n" + MALLOC_N)

def moved(name, params, under, read, guard="p == NULL || p->next == NULL", before="", cleanup=None, after_unfold="", ret="return v;", release=None, unfold=True):
    """The shape that needs the chain's step under a true flag and has the false alarm: the tail of `p` is moved into the fresh node `n` under `under`
    (the link is unset elsewhere), `read` is the statement with the chain, and `o` is opened and closed by hand behind it."""
    rel = under if release is None else release
    s = head(name, params)
    s += f"  if ({guard}) {{\n    free(n);\n    return 0;\n  }}\n"
    s += before
    s += f"  if ({under}) {{\n    n->next = p->next;\n    p->next = NULL;\n  }}\n"
    s += read
    s += UNFOLD if unfold else ""
    s += after_unfold
    s += (cleanup if cleanup is not None else f"  if ({rel}) {{\n    nodes_dispose(n);\n  }} else {{\n    free(n);\n  }}\n")
    s += f"  {ret}\n}}\n"
    return s

def pin_shape(name, read, tail="", link_init="", frees=True, unfold=True):
    """The shape of the flipped pin: the link is written only under `have`, to a fresh node."""
    s = (f"int {name}(struct node *o, int have)\n"
         "    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)\n"
         "    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))\n"
         "{\n")
    s += MALLOC_N.replace("  n->value = 1;\n", link_init + "  n->value = 1;\n")
    s += """  struct node *m = NULL;
  if (have) {
    m = (struct node *)malloc(sizeof(struct node));
    if (m == NULL) {
      abort();
    }
    m->next = NULL;
    m->value = 2;
    n->next = m;
  }
"""
    s += read
    s += UNFOLD if unfold else ""
    s += tail
    if frees:
        s += "  if (have) {\n    free(m);\n  }\n"
    s += "  free(n);\n  return v;\n}\n"
    return s

def write(path, expects, description, body, twin=None, native=None, exempt=None):
    lines = body.split("\n")
    text = (INC + NODE + body)
    hdr_len = None
    out = []
    n_expect = len(expects)
    head_lines = []
    for _ in expects:
        head_lines.append(None)
    if not expects:
        head_lines = ["// expect: verified"]
        if native:
            head_lines.append("// expect: native-ok")
    head_lines.append("// mode: c23, c++20")
    if twin:
        head_lines.append(f"// twin: {twin}")
    head_lines += [f"// {d}" for d in description]
    total = len(head_lines)
    text_lines = text.split("\n")
    marks = {}
    for i, l in enumerate(text_lines):
        for m in ("here", "read"):
            if f"// <- {m}" in l:
                assert m not in marks, (path, m)
                marks[m] = total + i + 1
    k = 0
    for i, h in enumerate(head_lines):
        if h is None:
            cat, mark = expects[k]
            head_lines[i] = f"// expect: error {cat} @ L{marks[mark]}"
            k += 1
    p = OUT / path
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text("\n".join(head_lines) + "\n" + text)

PRE = "Pre-registered from record 0073 item 19 (S18), before any run on Part U's build"
BASE = "Before item 19 the same program is `permission` at the `CERASTES_UNFOLD`: the link is unset where the flag is false and may be `o`"
P = "tests/memory/"

# ---- must-verify ----
write("own_via_cond_and.c", [], [
    "Pins: 0073 item 19: a chain read behind `&&` under a flag is opened under that flag; the tail moved into the fresh node is closed where the flag is true,",
    "so the step must fire there (a condition that is never true fails with `permission` at the read), and the link is unset where it is false",
    BASE, PRE + "; verifies in both modes"],
    DISPOSE + "\n" + moved("read_and", "int have", "have", "  int v = have && n->next->value > 0;\n"), native=True)

write("own_via_cond_or.c", [], [
    "Pins: 0073 item 19: a chain read behind `||` is opened where the left operand is false",
    BASE, PRE + "; verifies in both modes"],
    DISPOSE + "\n" + moved("read_or", "int have", "have", "  int v = !have || n->next->value > 0;\n"), native=True)

write("own_via_cond_select.c", [], [
    "Pins: 0073 item 19: a chain read in the second operand of `?:` is opened where the condition is true, and one read in the third where it is false",
    BASE, PRE + "; verifies in both modes"],
    DISPOSE + "\n" + moved("read_select", "int have", "have", "  int v = have ? n->next->value : 0;\n")
    + "\n" + moved("read_select_third", "int have", "have == 0", "  int v = have ? 0 : n->next->value;\n", release="!have"), native=True)

write("own_via_cond_if_writes.c", [], [
    "Pins: 0073 item 19: the condition of an `if` whose branch writes the flag keeps it: the range of an `if` ends with its controlling expression",
    BASE, PRE + "; verifies in both modes"],
    DISPOSE + "\n" + moved("read_if", "int have", "have", "  int v = 0;\n  if (have && n->next->value > 0) {\n    have = 0;\n    v = 1;\n  }\n",
                           before="  int taken = have;\n", release="taken"), native=True)

STATEMENTS = DISPOSE + """
int same(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int peek(struct node *q)
    CERASTES_REQUIRES(cerastes_owns(q->value))
    CERASTES_ENSURES(r, cerastes_owns(q->value) && r == q->value)
{
  return q->value;
}
"""
STATEMENTS += "\n" + moved("in_check", "int have", "have", "  CERASTES_CHECK(!have || n->next->value == n->next->value);\n  int v = 0;\n")
STATEMENTS += "\n" + moved("in_argument", "int have", "have", "  int v = same(have && n->next->value > 0);\n")
STATEMENTS += "\n" + moved("in_passed_link", "int have", "have", "  int v = have ? peek(n->next) : 0;\n")
STATEMENTS += "\n" + moved("in_switch", "int have", "have",
                           "  int v = 0;\n  switch (have ? n->next->value : 0) {\n  case 0:\n    v = 1;\n    break;\n  default:\n    v = 2;\n    break;\n  }\n")
STATEMENTS += "\n" + moved("in_second_declarator", "int have", "have", "  int k = have, v = k && n->next->value > 0;\n")
STATEMENTS += """
int in_return(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return have && n->next != NULL && n->next->value > 0;
}
"""
write("own_via_cond_statements.c", [], [
    "Pins: 0073 item 19: the condition stands in a `CERASTES_CHECK`, a call argument, a link passed to a parameter that carries an atom, a `switch`, a second",
    "declarator (its local's declaration stands in front of the step, so it is kept) and a `return` (which hands the list back, so it had no false alarm)",
    BASE + " (not the `return`)", PRE + "; verifies in both modes"],
    STATEMENTS, native=True)

write("own_via_cond_twice.c", [], [
    "Pins: 0073 item 19: a chain read at two places under two flags is opened under their disjunction; a step that keeps only the first place's flag fails",
    "where only the second holds",
    BASE, PRE + "; verifies in both modes"],
    DISPOSE + "\n" + moved("read_twice", "int a, int b", "a || b",
                           "  int v = (a && n->next->value > 0) || (b && n->next->value < 0);\n"), native=True)

write("own_via_cond_two_links.c", [], [
    "Pins: 0073 item 19: a chain of two links, both closed where the flag is true: both prefixes keep the flag (the null test of the second link reads memory)",
    BASE, PRE + "; verifies in both modes"],
    DISPOSE + "\n" + moved("read_two_links", "int have", "have",
                           "  int v = have && n->next->next != NULL && n->next->next->value > 0;\n"), native=True)

TYPES = DISPOSE + "\nenum state { EMPTY, FULL };\n"
TYPES += "\n" + moved("bool_flag", "int have", "have", "  int v = taken && n->next->value > 0;\n", before="  bool taken = have != 0;\n")
TYPES += "\n" + moved("char_flag", "int have", "have", "  int v = c && n->next->value > 0;\n", before="  char c = 0;\n  if (have) {\n    c = 1;\n  }\n")
TYPES += "\n" + moved("enum_flag", "int have", "have", "  int v = s == FULL && n->next->value > 0;\n",
                      before="  enum state s = EMPTY;\n  if (have) {\n    s = FULL;\n  }\n")
TYPES += "\n" + moved("pointer_flag", "int have", "have", "  int v = q != NULL && n->next->value > 0;\n",
                      before="  struct node *q = NULL;\n  if (have) {\n    q = n;\n  }\n")
write("own_via_cond_flag_types.c", [], [
    "Pins: 0073 item 19: the flag is a `bool`, a `char`, an enumeration compared with a constant, and a pointer local tested against `NULL`",
    BASE, PRE + "; verifies in both modes"],
    TYPES, native=True)

VALUES = DISPOSE
VALUES += "\n" + moved("positive_flag", "int k", "k > 0", "  int v = k > 0 && n->next->value > 0;\n")
VALUES += "\n" + moved("negative_bound", "int k", "k > -1", "  int v = k > -1 && n->next->value > 0;\n")
VALUES += "\n" + moved("ghost_flag", "int have", "have", "  CERASTES_CHECK(!g || n->next->value == n->next->value);\n  int v = 0;\n",
                       before="  CERASTES_GHOST(int g = have);\n")
write("own_via_cond_flag_values.c", [], [
    "Pins: 0073 item 19: the condition is a comparison, a comparison with a negated constant, and a ghost local in a `CERASTES_CHECK`",
    BASE, PRE + "; verifies in both modes"],
    VALUES, native=True)

ROOT = """
int no_flag(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return n != NULL && n->next != NULL && n->next->value > 0;
}
"""
write("own_via_cond_root_null.c", [], [
    "Pins: 0073 item 19: the null test of the chain's own root is left out of the condition (the guard says it already) and the test of the link reads memory",
    "and is dropped: nothing is left, so the program keeps item 18's text byte for byte",
    PRE + "; verifies in both modes"], ROOT, native=True)

SPLIT = DISPOSE
SPLIT += "\n" + moved("root_test_and_flag", "int have", "have", "  int v = n != NULL && have && n->next->value > 0;\n")
SPLIT += "\n" + moved("disjunction", "int have", "have", "  int v = n == NULL || !have || n->next->value > 0;\n")
SPLIT += "\n" + moved("negated_disjunction", "int a, int b", "!a && !b", "  int v = !(a || b) && n->next->value > 0;\n")
SPLIT += "\n" + moved("link_test_and_flag", "int have", "have", "  int v = have && n->next != NULL && n->next->value > 0;\n")
write("own_via_cond_split.c", [], [
    "Pins: 0073 item 19: a condition is split before it is judged (`&&` true, `||` false), so the flag is kept beside a null test of the root (left out) or of",
    "the link (memory, dropped), under `||` and under a negated disjunction",
    BASE, PRE + "; verifies in both modes"], SPLIT, native=True)

FOLD = """
int no_written_fold(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  return v;
}

int fold_under_the_same_if(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = 0;
  if (have) {
    v = n->next->value > 0;
    CERASTES_FOLD(cerastes_owns_block(m));
  }
  return v;
}

int fold_alone_under_an_if(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  if (have) {
    CERASTES_FOLD(cerastes_owns_block(m));
  }
  return v;
}
"""
write("own_via_cond_fold_mended.c", [], [
    "Pins: 0073 item 19, the ways out of its listed limit on a written `CERASTES_FOLD` behind a read under a flag: no written fold (cerastes folds on demand),",
    "or the fold under an `if` with the same condition, with the read inside it or in front of it",
    PRE + "; verifies in both modes"], FOLD, native=True)

ADDRESS = """
void set_seven(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_owns(*x) && *x == 7)
{
  *x = 7;
}

int stored(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = 0;
  if (have) {
    v = n->next->value > 0;
    int *q = &n->next->value;
    v = *q > v;
  }
  return v;
}

int passed(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = 0;
  if (have) {
    v = n->next->value > 0;
    set_seven(&n->next->value);
  }
  return v;
}

int stored_alone_under_an_if(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  if (have) {
    int *q = &n->next->value;
    v = *q > v;
  }
  return v;
}

int passed_alone_under_an_if(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  if (have) {
    set_seven(&n->next->value);
  }
  return v;
}
"""
write("own_via_cond_address_mended.c", [], [
    "Pins: 0073 item 19, the ways out of its listed limit on `&n->next->value` behind a read under a flag: the use stands under an `if` with the same",
    "condition, with the read inside that `if` or in front of it, stored and passed",
    PRE + "; verifies in both modes"], ADDRESS, native=True)

def alias(read, pre="  struct node *n = o;\n"):
    return ("""
int root_alias(struct node *o, int have)
    CERASTES_REQUIRES((o == NULL || cerastes_owns_block(o)) && o != NULL)
    CERASTES_ENSURES(r, o == NULL || cerastes_owns_block(o))
{
""" + pre + """  if (have) {
    n = (struct node *)malloc(sizeof(struct node));
    if (n == NULL) {
      abort();
    }
    n->next = NULL;
    n->value = 1;
  }
""" + read + UNFOLD + """  if (have) {
    free(n);
  }
  return v;
}
""")

write("own_via_limit_root_alias_mended.c", [], [
    "Pins: the way out of the listed limit of 0073 item 19 on the root variable's own `unfold`: the read stands in an `if` of its own",
    PRE + "; verifies in both modes"],
    alias("  int v = 0;\n  if (have) {\n    v = n->value > 0;\n  }\n"), native=True)

# ---- must-fail ----
write("negative/own_via_limit_root_alias.c", [("permission", "here")], [
    "Pins: LISTED LIMIT (0073 item 19, 'Not built'): the root variable's own `unfold` has no condition; where the flag is false the variable holds `o`, which",
    "the read's `unfold` opens: a correct program, `permission` at the written `CERASTES_UNFOLD`", PRE + "; 1 error(s): `permission` at the marked line"],
    alias("  int v = have && n->value > 0;\n").replace("  CERASTES_UNFOLD(cerastes_owns_block(o));", "  CERASTES_UNFOLD(cerastes_owns_block(o));  // <- here"),
    twin=P + "own_via_limit_root_alias_mended.c")

write("negative/own_via_cond_not_owned.c", [("permission", "here")], [
    "Pins: 0073 item 19: where the flag is true the link's node is no longer held (it was given to `nodes_dispose`): the step does not fire and the read",
    "is `permission`", PRE + "; 1 error(s): `permission` at the marked line"],
    DISPOSE + "\n" + moved("read_and", "int have", "have",
                           "  if (have) {\n    nodes_dispose(n->next);\n  }\n  int v = have && n->next->value > 0;  // <- here\n",
                           cleanup="  free(n);\n"),
    twin=P + "own_via_cond_and.c")

write("negative/own_via_cond_null_link.c", [("null-dereference", "here")], [
    "Pins: 0073 item 19: where the flag is true the link may be null (the test of `p->next` removed): the row of the read",
    PRE + "; 1 error(s): `null-dereference` at the marked line"],
    DISPOSE + "\n" + moved("read_or", "int have", "have", "  int v = !have || n->next->value > 0;  // <- here\n", guard="p == NULL"),
    twin=P + "own_via_cond_or.c")

write("negative/own_via_cond_wrong_value.c", [("check", "here")], [
    "Pins: 0073 item 19: the value read under the condition is not known to be zero", PRE + "; 1 error(s): `check` at the marked line"],
    DISPOSE + "\n" + moved("read_select", "int have", "have", "  int v = have ? n->next->value : 0;\n  CERASTES_CHECK(v == 0);  // <- here\n"),
    twin=P + "own_via_cond_select.c")

write("negative/own_via_cond_negated.c", [("uninitialized", "here"), ("null-dereference", "here"), ("permission", "here")], [
    "Pins: 0073 item 19: the flag negated: the read stands under `!have` while the link is written under `have`, so it is read where it is unset",
    PRE + "; rows of the read at the marked line"],
    "\n" + pin_shape("read_negated", "  int v = !have && n->next->value > 0;  // <- here\n", unfold=False),
    twin=P + "own_via_limit_unset_link_written_unfold.c")

write("negative/own_via_cond_negated_null.c", [("null-dereference", "here")], [
    "Pins: 0073 item 19: the flag negated while the link is set to a null pointer when the node is made: the read is under `!have`, where the link is null",
    PRE + "; rows of the read at the marked line"],
    "\n" + pin_shape("read_negated", "  int v = !have && n->next->value > 0;  // <- here\n", link_init="  n->next = NULL;\n", unfold=False),
    twin=P + "own_via_unset_link_mended.c")

write("negative/own_via_cond_two_links_null.c", [("null-dereference", "here")], [
    "Pins: 0073 item 19: a chain of two links whose second link may be null (its test removed)", PRE + "; 1 error(s): `null-dereference` at the marked line"],
    DISPOSE + "\n" + moved("read_two_links", "int have", "have", "  int v = have && n->next->next->value > 0;  // <- here\n"),
    twin=P + "own_via_cond_two_links.c")

write("negative/own_via_cond_missing_null_test.c", [("null-dereference", "here")], [
    "Pins: 0073 item 19: the flag is kept while the test of the link is gone: the link may be null where the flag is true",
    PRE + "; 1 error(s): `null-dereference` at the marked line"],
    DISPOSE + "\n" + moved("link_test_and_flag", "int have", "have", "  int v = have && n->next->value > 0;  // <- here\n", guard="p == NULL"),
    twin=P + "own_via_cond_split.c")

write("negative/own_via_cond_ghost_negated.c", [("uninitialized", "here"), ("null-dereference", "here"), ("permission", "here")], [
    "Pins: 0073 item 19: a ghost flag negated: the link is read where it is unset", PRE + "; rows of the read at the marked line"],
    DISPOSE + "\n" + moved("ghost_flag", "int have", "have", "  CERASTES_CHECK(g || n->next->value == n->next->value);  // <- here\n  int v = 0;\n",
                           before="  CERASTES_GHOST(int g = have);\n", unfold=False, cleanup="  if (have) {\n    nodes_dispose(n);\n  } else {\n    free(n);\n  }\n"),
    twin=P + "own_via_cond_flag_values.c")

LIMIT = "Pins: LISTED LIMIT (0073 item 19, 'Not built'): "
AT = " a correct program, `permission` at the written `CERASTES_UNFOLD`"
def unfold_marked(s):
    return s.replace("  CERASTES_UNFOLD(cerastes_owns_block(o));", "  CERASTES_UNFOLD(cerastes_owns_block(o));  // <- here")

write("negative/own_via_cond_limit_written.c", [("permission", "here")], [
    LIMIT + "a condition over a local that the statement writes (`have = have && ...`) is dropped;" + AT, PRE + "; 1 error(s): `permission` at the marked line"],
    DISPOSE + "\n" + unfold_marked(moved("read_written", "int have", "have", "  have = have && n->next->value > 0;\n  int v = have;\n",
                                         before="  int taken = have;\n", release="taken")),
    twin=P + "own_via_cond_if_writes.c")

write("negative/own_via_cond_limit_comma.c", [("permission", "here")], [
    LIMIT + "a condition over a local that the statement writes (the comma form) is dropped;" + AT, PRE + "; 1 error(s): `permission` at the marked line"],
    DISPOSE + "\n" + unfold_marked(moved("read_comma", "int have", "have", "  int k = 0;\n  int v = (k = have, k && n->next->value > 0);\n")),
    twin=P + "own_via_cond_statements.c")

write("negative/own_via_cond_limit_memory.c", [("permission", "here")], [
    LIMIT + "a condition that reads memory (a member of a node) is dropped;" + AT, PRE + "; 1 error(s): `permission` at the marked line"],
    DISPOSE + "\n" + unfold_marked(moved("read_memory", "int have", "have", "  int v = n->value != 0 && n->next->value > 0;\n",
                                         before="  n->value = have != 0;\n")),
    twin=P + "own_via_cond_ways_out.c")

write("negative/own_via_cond_limit_address_taken.c", [("permission", "here")], [
    LIMIT + "a condition over a local whose address is taken is dropped;" + AT, PRE + "; 1 error(s): `permission` at the marked line"],
    DISPOSE + "\n" + unfold_marked(moved("read_address_taken", "int have", "have", "  int v = have && n->next->value > 0;\n",
                                         before="  int *q = &have;\n", release="*q")),
    twin=P + "own_via_cond_flag_types.c")

write("negative/own_via_cond_limit_written_fold.c", [("permission", "here")], [
    "Pins: LISTED LIMIT (0073 item 19, 'What can newly fail'): a written `CERASTES_FOLD` of the link's node behind a read under a flag relied on the",
    "unconditional `unfold`; where the flag is false the node is closed already: `permission` at the fold", PRE + "; 1 error(s): `permission` at the marked line"],
    """
int fold_behind(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
  CERASTES_FOLD(cerastes_owns_block(m));  // <- here
  return v;
}
""", twin=P + "own_via_cond_fold_mended.c")

def address(use, stmt):
    return """
void set_seven(int *x)
    CERASTES_REQUIRES(cerastes_owns(*x))
    CERASTES_ENSURES(cerastes_owns(*x) && *x == 7)
{
  *x = 7;
}

int """ + use + """(struct node *n, int have)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  if (n->next == NULL) {
    return 0;
  }
  int v = have && n->next->value > 0;
""" + stmt + """  return v;
}
"""

write("negative/own_via_cond_limit_address_stored.c", [("null-dereference", "here"), ("permission", "read")], [
    "Pins: LISTED LIMIT (0073 item 19, 'What can newly fail'): `&n->next->value` stored behind a read under a flag: item 18 opens nothing for an address",
    "and the node is closed where the flag is false", PRE + "; 2 error(s), as `own_via_limit_address_of_chain.c`"],
    address("stored", "  int *q = &n->next->value;  // <- here\n  v = *q > v;  // <- read\n"), twin=P + "own_via_cond_address_mended.c")

write("negative/own_via_cond_limit_address_passed.c", [("null-dereference", "here"), ("permission", "here")], [
    "Pins: LISTED LIMIT (0073 item 19, 'What can newly fail'): `&n->next->value` passed to a callee behind a read under a flag: item 18 opens nothing for",
    "an address and the node is closed where the flag is false", PRE + "; errors at the marked line"],
    address("passed", "  set_seven(&n->next->value);  // <- here\n"), twin=P + "own_via_cond_address_mended.c")


write("negative/own_via_cond_root_null_link.c", [("null-dereference", "here")], [
    "Pins: 0073 item 19: the test of the link removed beside the root's null test: the link may be null", PRE + "; 1 error(s): `null-dereference` at the marked line"],
    """
int no_flag(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
    CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{
  return n != NULL && n->next->value > 0;  // <- here
}
""", twin=P + "own_via_cond_root_null.c")

write("negative/own_via_cond_twice_negated.c", [("uninitialized", "here"), ("null-dereference", "here"), ("permission", "here")], [
    "Pins: 0073 item 19: the second flag negated: the second read stands under `!b` while the link is written under `a || b`, so it is read where it is unset",
    PRE + "; rows of the read at the marked line"],
    DISPOSE + "\n" + moved("read_twice", "int a, int b", "a || b",
                           "  int v = (a && n->next->value > 0) || (!b && n->next->value < 0);  // <- here\n", unfold=False),
    twin=P + "own_via_cond_twice.c")

# ---- the ways out that the page names for a condition that item 19 does not put in front of the opening ----
def ways(name, params, under, read, before="", release=None):
    return moved(name, params, under, read, before=before, release=release)

WAYS = DISPOSE + "\n"
WAYS += moved("null_at_birth", "int have", "have", "  int v = n->value != 0 && n->next->value > 0;\n",
              before="  n->next = NULL;\n  n->value = have != 0;\n")
WAYS += "\n" + moved("copy_of_memory", "int have", "have", "  bool h = n->value != 0;\n  int v = h && n->next->value > 0;\n",
                      before="  n->value = have != 0;\n")
WAYS += "\n" + moved("copy_of_address_taken", "int have", "have", "  int h = *q;\n  int v = h && n->next->value > 0;\n",
                      before="  int *q = &have;\n")
WAYS += "\n" + moved("copy_of_written", "int have", "have", "  int h = have;\n  have = h && n->next->value > 0;\n  int v = have;\n",
                      before="  int taken = have;\n", release="taken")
WAYS += "\n" + moved("own_if_of_memory", "int have", "have", "  int v = 0;\n  if (n->value != 0) {\n    v = n->next->value > 0;\n  }\n",
                      before="  n->value = have != 0;\n")
WAYS += "\n" + moved("own_if_of_written", "int have", "have", "  if (have) {\n    have = n->next->value > 0;\n  }\n  int v = have;\n",
                      before="  int taken = have;\n", release="taken")
write("own_via_cond_ways_out.c", [], [
    "Pins: 0073 item 19, the ways out where the condition is not put in front of the opening: the link is set to a null pointer when the node is made, the flag",
    "is copied into a local, or the read stands in an `if` of its own",
    PRE + "; verifies in both modes"], WAYS, native=True)

# ---- the flip (question 1703): the file leaves negative/ ----
src = Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s18/tests/memory/negative/own_via_limit_unset_link_written_unfold.c").read_text()
body = src[src.index("#include <cerastes.h>"):].replace("  CERASTES_UNFOLD(cerastes_owns_block(o));  // <- here\n", "  CERASTES_UNFOLD(cerastes_owns_block(o));\n")
hdr = ["// expect: verified", "// expect: native-ok", "// mode: c23, c++20",
       "// Pins: 0073 item 19 (question 1210): a link that is written only under a flag and read under the same flag, then a written `CERASTES_UNFOLD` of another",
       "// list: the read's `unfold` stands under the flag, so where the flag is false `o` stays closed, whatever value the unset link has (a correct program that",
       "// verified before S13 and was `permission` from S13 to item 19)",
       "// The one approved change of an expect line in S18 (question 1703); the file left `negative/`"]
(OUT / "own_via_limit_unset_link_written_unfold.c").write_text("\n".join(hdr) + "\n" + body)
