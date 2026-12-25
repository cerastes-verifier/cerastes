import pathlib
E=pathlib.Path("/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/audit-r1/e")
H='''#include <cerastes.h>
#include <stdlib.h>
struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
int f(struct node *t, int k)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  int r = 0;
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
%s
    t = t->next;
  }
  return r;
}
'''
def inner(ind, jump="break"): return f'''{ind}struct node *u = t->next;
{ind}CERASTES_INVARIANT(u == NULL || cerastes_owns_block(u))
{ind}while (u != NULL) {{
{ind}  if (u->value == 5) {{
{ind}    {jump};
{ind}  }}
{ind}  u = u->next;
{ind}}}
'''
def mid(s, m=3): return f'''    int i = 0;
    CERASTES_INVARIANT(t != NULL && cerastes_owns_block(t) && 0 <= i && i <= {m})
    CERASTES_DECREASES({m} - i)
    while (i < 3) {{
{s}      i++;
    }}
'''
P={"e1_mid_return": mid(inner("      ")+"      if (u != NULL) {\n        return 4;\n      }\n"),
 "e2_mid_break": mid(inner("      ")+"      if (u != NULL) {\n        break;\n      }\n"),
 "e3_mid_continue": mid(inner("      ")+"      if (u != NULL) {\n        i++;\n        continue;\n      }\n",4),
 "e4_return_behind": inner("    ")+"    if (u != NULL) {\n      return 4;\n    }\n",
 "e5_break_behind": inner("    ")+"    if (u != NULL) {\n      break;\n    }\n",
 "e6_return_in_inner_and_behind": inner("    ","return 1")+"    if (u == NULL && k == 3) {\n      return 4;\n    }\n    if (u == NULL) {\n      r = 1;\n    }\n",
 "e7_return_in_switch_behind": inner("    ")+"    switch (k) {\n    case 1:\n      if (u == NULL) {\n        return 5;\n      }\n      break;\n    default:\n      break;\n    }\n",
 "e8_return_before_inner": "    if (t->value == 9) {\n      return 8;\n    }\n"+inner("    ")+"    if (u != NULL) {\n      r = 1;\n    }\n"}
for n,b in P.items(): (E/(n+".c")).write_text(H%b.rstrip("\n"))
