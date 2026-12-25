import pathlib,re
E=pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/audit-r1/e")
H='''#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int f(struct node *t, struct node *b, int k)
    CERASTES_REQUIRES((t == NULL || cerastes_owns_block(t)) && (b == NULL || cerastes_owns_block(b)))
    CERASTES_ENSURES((t == NULL || cerastes_owns_block(t)) && (b == NULL || cerastes_owns_block(b)))
{
  int r = 0;
  struct node *p = t;
  CERASTES_INVARIANT((p == NULL || cerastes_owns_block(p)) %(oinv)s)
  while (p != NULL) {
%(body)s
    p = p->next;
  }
  return r;
}
'''
def walk(ind, v, h, jump, val=2):
    return f'''{ind}struct node *{v} = {h};
{ind}CERASTES_INVARIANT({v} == NULL || cerastes_owns_block({v}))
{ind}while ({v} != NULL) {{
{ind}  if ({v}->value == {val}) {{
{ind}    {jump};
{ind}  }}
{ind}  {v} = {v}->next;
{ind}}}
'''
B="&& (b == NULL || cerastes_owns_block(b))"
def mid(inner): return '''    int i = 0;
    CERASTES_INVARIANT(0 <= i && i <= 3 && (b == NULL || cerastes_owns_block(b)))
    CERASTES_DECREASES(3 - i)
    while (i < 3) {
'''+inner+'''      i++;
    }
'''
P={
 "e1_mid_return": (B, mid(walk("      ","q","b","break")+"      if (q != NULL) {\n        return 4;\n      }\n")),
 "e2_mid_break": (B, mid(walk("      ","q","b","break")+"      if (q != NULL) {\n        break;\n      }\n")),
 "e3_mid_continue": (B, mid(walk("      ","q","b","break")+"      if (q != NULL) {\n        i++;\n        continue;\n      }\n").replace("i <= 3","i <= 4").replace("3 - i","4 - i")),
 "e4_other_list_return_behind": (B, walk("    ","q","b","break")+"    if (q != NULL) {\n      return 4;\n    }\n"),
 "e5_other_list_break_behind": (B, walk("    ","q","b","break")+"    if (q != NULL) {\n      break;\n    }\n"),
 "e6_other_list_return_in_inner_and_behind": (B, walk("    ","q","b","return 1")+"    if (q == NULL && k == 3) {\n      return 4;\n    }\n    if (q == NULL) {\n      r = 1;\n    }\n"),
 "e7_return_in_switch_behind": (B, walk("    ","q","b","break")+"    switch (k) {\n    case 1:\n      if (q == NULL) {\n        return 5;\n      }\n      break;\n    default:\n      break;\n    }\n"),
}
for n,(o,b) in P.items(): (E/(n+".c")).write_text(H%dict(oinv=o,body=b.rstrip("\n")))
