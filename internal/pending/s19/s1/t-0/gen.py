# Writes the reproducers that the notes give only as text (table T-0 of S19 session 1).
import pathlib, sys
T = pathlib.Path(sys.argv[1])
HEAD = "#include <cerastes.h>\n#include <limits.h>\n#include <stddef.h>\n#include <stdlib.h>\n\n"

def w(name, text):
    (T / name).write_text(text)

# C5: ten calls by reference over one list (after tests/memory/pred_arg_push_address.c)
c5 = HEAD + """struct node {
  struct node *next;
  int value;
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

void push(struct node **n, int v)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n) && nodes_count(*n) < INT_MAX)
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n) && *n != NULL && nodes_count(*n) == cerastes_old_value(nodes_count(*n)) + 1)
{
  struct node *node = (struct node *)malloc(sizeof(struct node));
  if (node == NULL) {
    abort();
  }
  struct node *first = *n;
  node->next = first;
  node->value = v;
  CERASTES_FOLD(nodes(node));
  *n = node;
}

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes_count(n))
{
  CERASTES_UNFOLD(nodes(n));
  if (n != NULL) {
    struct node *next = n->next;
    free(n);
    nodes_dispose(next);
  }
}

int main(void)
{
  struct node *head = NULL;
  CERASTES_FOLD(nodes(head));
%s  CERASTES_CHECK(nodes_count(head) == %d);
  nodes_dispose(head);
  return 0;
}
"""
for n in (4, 10):
    w("c5_push%d.c" % n, c5 % ("".join("  push(&head, %d);\n" % i for i in range(n)), n))

# C10: a structure of 2, 4, 6, 8 int members lent whole by reads(*p)
for n in (2, 4, 6, 8):
    names = "abcdefgh"[:n]
    w("c10_n%d.c" % n, HEAD + "struct s {\n" + "".join("  int %s;\n" % c for c in names) + "};\n\n"
      "int first(const struct s *p)\n"
      "    CERASTES_REQUIRES(cerastes_reads(*p))\n"
      "    CERASTES_ENSURES(r, cerastes_reads(*p) && r == p->a)\n"
      "{\n  return p->a;\n}\n\n"
      "int main(void)\n{\n  struct s v = {%s};\n" % ", ".join(str(i + 1) for i in range(n)) +
      "  int x = first(&v);\n  CERASTES_CHECK(x == 1);\n  return 0;\n}\n")

# C3: eight escaped static locals and a function without a body
c3 = HEAD + "void set_hook(void (*h)(void))\n    CERASTES_ENSURES(true);\n\nvoid fire(void)\n    CERASTES_ENSURES(true);\n\n"
for n in (4, 8):
    body = "".join("static void cb%d(void)\n{\n  static int n = 0;\n  n = %d;\n  fire();\n}\n\n" % (i, i) for i in range(n))
    w("c3_static%d.c" % n, c3 + body + "int main(void)\n{\n" + "".join("  set_hook(cb%d);\n" % i for i in range(n)) + "  fire();\n  return 0;\n}\n")

# E6: the address of an element of a local array of matrix-member structures, chosen by a conditional
w("e6_cond_index.c", HEAD + """struct W {
  int n;
  int m[2][2];
};

void gw(struct W *)
{
  (void)0;
}

void pass(int c)
{
  struct W v[2];
  gw(&v[c ? 1 : 0]);
}
""")

# E7 (i): requires applies a pure function with a quantified clause over a parameter that no written quantifier subscripts
e7 = HEAD + """CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int total(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && cerastes_forall(nonneg, a, n))
{
  return a[0];
}

int g(const int *a, int n)
    CERASTES_REQUIRES(n == 3 && cerastes_reads_range(a, n) && a[0] >= 0 && a[1] >= 0 && a[2] >= 0 && total(a, n) >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 0)
{
  return 0;
}

"""
w("e7_literal_call.c", e7 + "void f(void)\n{\n  int a[4] = {1, 2, 3, 4};\n  (void)g(a, 3);\n}\n")
w("e7_variable_call.c", e7 + "void f(void)\n{\n  int a[4] = {1, 2, 3, 4};\n  const int *p = a;\n  int n = 3;\n  (void)g(p, n);\n}\n")

# E12: a pass-through of owns(*pp) && owns(**pp), without and with the tie
for tie in ("", " && *pp == cerastes_old(*pp)"):
    name = "e12_tie.c" if tie else "e12_no_tie.c"
    contract = ("    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))\n"
                "    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(**pp)%s)\n" % tie)
    w(name, HEAD + "void f2(int **pp)\n" + contract + "{\n  (void)pp;\n}\n\nvoid ok2(int **pp)\n" + contract + "{\n  f2(pp);\n}\n")
# E12 with a user error printed first in the same function
w("e12_user_error_first.c", HEAD + "void f2(int **pp)\n    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))\n"
  "    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_owns(**pp))\n{\n  CERASTES_CHECK(pp == NULL);\n}\n")

# E2: a by-value structure of N scalar cells
for cells, inner, outer in ((256, 16, 16), (512, 16, 32), (1024, 32, 32), (1280, 32, 40), (1536, 32, 48), (2048, 32, 64), (4095, 65, 63)):
    decl = ("struct in {\n" + "".join("  int m%d;\n" % i for i in range(inner)) + "};\n\nstruct out {\n" +
            "".join("  struct in a%d;\n" % i for i in range(outer)) + "};\n\n")
    for kind, claim in (("right", 1), ("wrong", 2)):
        w("e2/e2_%d_%s.c" % (cells, kind), HEAD + decl +
          "int f(struct out s)\n    CERASTES_REQUIRES(s.a0.m0 == 1)\n    CERASTES_ENSURES(r, r == %d)\n{\n  return s.a0.m0;\n}\n" % claim)
