# my programs for record 0087 item 4 (F5); writes p/<name>.c, pairs <base>_ok / <base>_<wrong>
import os
D = os.path.dirname(os.path.abspath(__file__)) + "/p"
HEAD = """#include <cerastes.h>
#include <stdlib.h>

struct buf {
  int *data CERASTES_OWNING;
  int n;
%s};
"""
INV = "v == NULL || v->data == NULL || cerastes_owns_block(v->data)"
INV0 = "v == NULL || i != 0 || v->data == NULL || cerastes_owns_block(v->data)"

import re
def filled(m):
    ind, x = m.group(1), m.group(2)
    return "%s%s->data = (int *)malloc(sizeof(int));\n%sif (%s->data != NULL) {\n%s  *%s->data = 1;\n%s}\n" % (ind, x, ind, x, ind, x, ind)

def write(name, text):
    # a written site asks for a value in the block at the end of an iteration: every new block is filled
    text = re.sub(r"( *)(\w)->data = \(int \*\)malloc\(sizeof\(int\)\);\n(?! *if \(\2->data != NULL\))", filled, text)
    open(D + "/" + name + ".c", "w").write(text)

def head(extra=""):
    return HEAD % extra

def new_v(name="v", ret="return 0;"):
    return """  struct buf *%s CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (%s == NULL) {
    %s
  }
""" % (name, name, ret)

# 1. a plain member of v's own type beside data; v freed in the body
def peer(kind):
    body = {
        "ok": "    if (v != NULL) {\n      free(v->data);\n      free(v);\n    }\n",
        "dfree": "    if (v != NULL) {\n      free(v->data);\n      free(v->data);\n      free(v);\n    }\n",
        "leak": "    if (v != NULL) {\n      free(v);\n    }\n",
    }[kind if kind != "dangling" else "ok"]
    put = """    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      v->n = i;
      v->peer = NULL;
    }
"""
    if kind == "dangling":
        put = "    if (i > 100) {\n      *pv = NULL;\n    }\n"
    return head("  struct buf *peer;\n") + """
int f(void)
{
""" + new_v() + """  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(%s)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
""" % INV + body + put + """    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}
"""
for k in ("ok", "dfree", "leak", "dangling"):
    write("peer_" + k, peer(k))

# 2. goto out and a do exit after free(v), with and without another address-taken variable written by name
def leave(form, z, kind):
    zdecl = "  int z = 0;\n  int *pz = &z;\n" if z else ""
    zset = "    z = i;\n" if z else ""
    zuse = "  CERASTES_CHECK(*pz <= 3);\n" if z else ""
    zinv = "  CERASTES_INVARIANT(0 <= z && z <= 3)\n" if z else ""
    free_all = "      free(v->data);\n      free(v);\n"
    if kind == "leak":
        free_all = "      free(v);\n"
    if kind == "dfree":
        free_all = "      free(v->data);\n      free(v->data);\n      free(v);\n"
    s = head() + """
int f(void)
{
""" + new_v() + """  struct buf **pv = &v;
  v->data = (int *)malloc(sizeof(int));
  (void)pv;
""" + zdecl + """  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
""" + zinv + """  CERASTES_INVARIANT(%s)
  CERASTES_DECREASES(3 - i)
""" % INV
    if form == "goto":
        leave_ = free_all + "      goto out;\n"
        if kind == "uaf":
            leave_ = free_all + "      goto use;\n"
        s += """  while (i < 3) {
""" + zset + """    if (v != NULL && i == 1) {
""" + leave_ + """    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
""" + ("  return 0;\nuse:\n  if (v != NULL) {\n    free(v);\n  }\n" if kind == "uaf" else "out:\n") + zuse + """  return 0;
}
"""
    else:
        s += """  do {
""" + zset + """    i = i + 1;
    if (v != NULL && i == 3) {
""" + free_all + """    }
  } while (i < 3);
""" + ("  if (v != NULL) {\n    free(v);\n  }\n" if kind == "uaf" else "") + zuse + """  return 0;
}
"""
    return s
for form in ("goto", "do"):
    for z in (False, True):
        for k in ("ok", "leak", "dfree", "uaf"):
            write("%s%s_%s" % (form, "z" if z else "", k), leave(form, z, k))

# 3. the user's site held across a back edge: kept for two rounds and freed later
def held(kind):
    free2 = "      free(v->data);\n      v->data = NULL;\n"
    if kind == "uaf":
        free2 = "      free(v->data);\n"
    third = "    if (v != NULL && i == 1 && v->data != NULL) {\n      *v->data = 2;\n    }\n"
    if kind == "uaf":
        third = "    if (v != NULL && i == 2 && v->data != NULL) {\n      *v->data = 2;\n    }\n"
    at = "1" if kind == "uaf" else "2"
    replace = ""
    if kind == "leak":
        replace = """    if (i == 1) {
      free(v);
      *pv = (struct buf *)calloc(1, sizeof(struct buf));
    }
"""
    end = "    free(v->data);\n"
    return head() + """
int f(void)
{
""" + new_v() + """  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(%s)
  CERASTES_INVARIANT(v == NULL || i != 0 || v->data == NULL)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL && i == 0) {
      v->data = (int *)malloc(sizeof(int));
      if (v->data != NULL) {
        *v->data = 1;
      }
    }
""" % INV + third + """    if (v != NULL && i == %s) {
""" % at + free2 + """    }
""" + replace + """    i = i + 1;
  }
  if (v != NULL) {
""" + ("    free(v->data);\n" if kind != "uaf" else "") + """    free(v);
  }
  (void)pv;
  return 0;
}
"""
for k in ("ok", "uaf", "leak"):
    write("held2_" + k, held(k))

# 4. two address-taken owners with a site each
def two(kind):
    b_body = """    if (w != NULL) {
      free(w->data);
      free(w);
    }
    *pw = (struct buf *)malloc(sizeof(struct buf));
    if (w != NULL) {
      w->data = (int *)malloc(sizeof(int));
      w->n = i;
    }
"""
    a_free = "    if (v != NULL) {\n      free(v->data);\n      free(v);\n    }\n"
    if kind == "leak":
        a_free = "    if (v != NULL) {\n      free(v);\n    }\n"
    if kind == "dfree":
        b_body = b_body.replace("      free(w->data);\n", "      free(w->data);\n      free(w->data);\n")
    return head() + """
int f(void)
{
""" + new_v() + new_v("w", "free(v);\n    return 0;") + """  struct buf **pv = &v;
  struct buf **pw = &w;
  v->data = (int *)malloc(sizeof(int));
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(%s)
  CERASTES_INVARIANT(w == NULL || w->data == NULL || cerastes_owns_block(w->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
""" % INV + a_free + """    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      v->n = i;
    }
""" + b_body + """    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  if (w != NULL) {
    free(w->data);
    free(w);
  }
  return 0;
}
"""
for k in ("ok", "leak", "dfree"):
    write("two_" + k, two(k))

# 5. a second owning member that the invariant does not name
def second(kind):
    body = """    if (v != NULL) {
      free(v->data);
      free(v->aux);
      free(v);
    }
"""
    if kind == "leak":
        body = body.replace("      free(v->aux);\n", "")
    if kind == "freed":
        body = body.replace("      free(v->aux);\n", "      free(v->aux);\n      free(v->aux);\n")
    return head("  int *aux CERASTES_OWNING;\n") + """
int f(void)
{
""" + new_v() + """  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(%s)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
""" % INV + body + """    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      v->aux = (int *)malloc(sizeof(int));
      v->n = i;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v->aux);
    free(v);
  }
  return 0;
}
"""
for k in ("ok", "leak", "freed"):
    write("second_" + k, second(k))

# 6. calloc replaced by malloc, the int read later
def c2m(kind):
    setn = "      v->n = i;\n" if kind == "ok" else ""
    return head() + """
int f(void)
{
""" + new_v() + """  struct buf **pv = &v;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(s == 0 || s == 1)
  CERASTES_INVARIANT(%s)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (v != NULL) {
      free(v->data);
      free(v);
    }
    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = NULL;
""" % INV + setn + """    }
    if (v != NULL && v->n == 1) {
      s = 1;
    }
    i = i + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return s;
}
"""
for k in ("ok", "uninit"):
    write("c2m_" + k, c2m(k))

# 7. a `for` loop, and `v` declared by the `for` statement
def forloop(kind):
    free_ = "    if (v != NULL) {\n      free(v->data);\n      free(v);\n    }\n"
    if kind == "leak":
        free_ = "    if (v != NULL) {\n      free(v);\n    }\n"
    return head() + """
int f(void)
{
""" + new_v() + """  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(%s)
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; ++i) {
""" % INV + free_ + """    *pv = (struct buf *)malloc(sizeof(struct buf));
    if (v != NULL) {
      v->data = (int *)malloc(sizeof(int));
      v->n = i;
    }
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}
"""
for k in ("ok", "leak"):
    write("for_" + k, forloop(k))

# 8. an outer loop around it
def outer(kind):
    free_ = "      if (v != NULL) {\n        free(v->data);\n        free(v);\n      }\n"
    if kind == "dfree":
        free_ = "      if (v != NULL) {\n        free(v->data);\n        free(v->data);\n        free(v);\n      }\n"
    if kind == "leak":
        free_ = "      if (v != NULL) {\n        free(v);\n      }\n"
    return head() + """
int f(void)
{
""" + new_v() + """  struct buf **pv = &v;
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2)
  CERASTES_INVARIANT(%s)
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 2)
    CERASTES_INVARIANT(%s)
    CERASTES_DECREASES(2 - i)
    while (i < 2) {
""" % (INV, INV) + free_ + """      *pv = (struct buf *)malloc(sizeof(struct buf));
      if (v != NULL) {
        v->data = (int *)malloc(sizeof(int));
        v->n = i;
      }
      i = i + 1;
    }
    k = k + 1;
  }
  if (v != NULL) {
    free(v->data);
    free(v);
  }
  return 0;
}
"""
for k in ("ok", "dfree", "leak"):
    write("outer_" + k, outer(k))
