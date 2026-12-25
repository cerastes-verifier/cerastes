import pathlib
D=pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/audit-r1/d")
H='''#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
'''
SIG='''    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
'''
def outer(mid, pre="", post="", tail="  return 0;\n"):
    return H+"int f(struct node *t, int k)\n"+SIG+pre+'''  CERASTES_INVARIANT((t == NULL || cerastes_owns_block(t)) && 0 <= k && k <= 10)
  CERASTES_DECREASES(10 - k)
  while (k < 10) {
    struct node *u = NULL;
    if (t != NULL) {
      u = t->next;
      CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
      while (u != NULL) {
        if (u->value == 5) {
          break;
        }
        u = u->next;
      }
    }
'''+mid+'''    if (t != NULL) {
      t = t->next;
    }
    k++;
'''+post+"  }\n"+tail+"}\n"
P={}
P["d1_return_behind_inner"]=outer("    if (u != NULL) {\n      return 2;\n    }\n")
P["d2_break_behind_inner"]=outer("    if (u != NULL) {\n      break;\n    }\n")
P["d3_continue_behind_inner"]=outer("    if (u != NULL) {\n      k++;\n      continue;\n    }\n")
P["d4_return_no_inner_mention"]=outer("    if (k == 4) {\n      return 2;\n    }\n")
P["d5_return_after_place"]=outer("    int z = u != NULL ? 1 : 0;\n    if (z == 1) {\n      return 2;\n    }\n")
P["d6_return_in_loop_behind_inner"]=outer('''    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      if (i == k) {
        return 6;
      }
      i++;
    }
    if (u != NULL) {
      k = 9;
    }
''')
W1='''  struct node *%(p)s = %(h)s;
  CERASTES_INVARIANT(%(p)s == NULL || cerastes_owns_block(%(p)s))
  while (%(p)s != NULL) {
    if (%(p)s->value == %(v)s) {
      %(j)s;
    }
    %(p)s = %(p)s->next;
  }
'''
two='''int f(struct node *a, struct node *b, int k)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)))
{
'''
P["d7_two_lent"]=H+two+W1%dict(p="p",h="a",v=1,j="break")+W1%dict(p="q",h="b",v=2,j="return 3")+'''  if (p == NULL && k == 1) {
    return 1;
  }
  if (q == NULL) {
    return 2;
  }
  return p != NULL ? 1 : 0;
}
'''
P["d8_switch"]=H+two+'''  struct node *p = a;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    switch (p->value) {
    case 1:
      return 1;
    case 2:
      break;
    default:
      k = 0;
      break;
    }
    p = p->next;
  }
  switch (k) {
  case 1:
    if (p == NULL) {
      break;
    }
    return 4;
  default:
    break;
  }
  return 0;
}
'''
P["d9_return_in_loop_behind_walk"]=H+two+W1%dict(p="p",h="a",v=1,j="break")+'''  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == k) {
      return 6;
    }
    i++;
  }
  if (p != NULL) {
    k = 9;
  }
  return 0;
}
'''
P["d10_dowhile0"]=H+two+'''  int r = 0;
  do {
'''+W1%dict(p="p",h="a",v=1,j="break")+'''    if (p == NULL) {
      break;
    }
    if (p->value == 3) {
      return 7;
    }
    r = 1;
  } while (0);
  return r;
}
'''
P["d11_inner_ordinary_return_then_walk"]=H+two+'''  struct node *p = a;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  while (p != NULL) {
    struct node *q = b;
    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
      if (i == k) {
        return 6;
      }
      i++;
    }
    p = p->next;
  }
  return 0;
}
'''
for n,t in P.items(): (D/(n+".c")).write_text(t)
