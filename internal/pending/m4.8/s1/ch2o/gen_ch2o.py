#!/usr/bin/env python3
"""CH2O's example programs (Krebbers, thesis 2015, ch. 2 and 6.3) as small C23 programs. Each header line names the
thesis page and CH2O's verdict. Not tests: run once per build with run_ch2o.sh."""
from pathlib import Path

ROOT = Path(__file__).resolve().parent

P = {}


def add(name, page, verdict, body, note=""):
    P[name] = (page, verdict, note, body)


INC = "#include <cerastes.h>\n#include <stdlib.h>\n"

add("c01_goto_dangling", "p.25 (2.5.1)", "undefined: the second test of p is on a dangling pointer", """
int main(void)
{
  int *p = NULL;
  {
    int j = 10;
    p = &j;
  }
  if (p) {
    return (*p);
  }
  return 0;
}
""", "the thesis jumps back with a goto, which cerastes does not support: the block ends the lifetime here")

add("c02_bytewise_copy", "p.26 (2.5.2)", "defined: unsigned char may copy padding", """
struct S {
  short x;
  short *r;
};

int main(void)
{
  struct S s1 = {10, NULL};
  s1.r = &s1.x;
  struct S s2;
  for (int i = 0; i < (int)sizeof(struct S); i++) {
    ((unsigned char *)&s2)[i] = ((unsigned char *)&s1)[i];
  }
  return s2.x;
}
""")

add("c03_padding", "p.27 (2.5.3)", "defined, the value is unspecified: a member store writes the padding", """
struct S {
  char x;
  char y;
  char z;
};

int main(void)
{
  struct S s = {1, 1, 1};
  ((unsigned char *)&s)[3] = 10;
  s.x = 0;
  s.y = 0;
  s.z = 0;
  return ((unsigned char *)&s)[3];
}
""")

add("c04_aliased_call", "p.28 (2.5.4)", "defined: with p == q, f returns the value before the store", """
int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(cerastes_owns(*p) && cerastes_reads(*q))
{
  int z = *q;
  *p = 10;
  return z;
}

int main(void)
{
  int x = 1;
  int r = f(&x, &x);
  CERASTES_CHECK(r == 1);
  return 0;
}
""")

add("c05_effective_types", "p.28 (2.5.5)", "undefined: union variant accessed through a stale pointer", """
union int_or_short {
  int x;
  short y;
};

short g(int *p, short *q)
{
  short z = *q;
  *p = 10;
  return z;
}

int main(void)
{
  union int_or_short u = {.y = 3};
  int *p = &u.x;
  short *q = &u.y;
  return g(p, q);
}
""")

add("c06_punning_pointer", "p.30 (2.5.6)", "undefined: punning through a pointer to a variant", """
union int_or_short {
  int x;
  short y;
};

int main(void)
{
  union int_or_short u = {.x = 3};
  short *p = &u.y;
  return *p;
}
""")

add("c07_free_malloc_eq", "p.30 (2.5.7), p.102", "undefined: p is indeterminate after free", """
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 0;
  }
  free(p);
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return 0;
  }
  if (p == q) {
    *q = 10;
    *p = 14;
  }
  free(q);
  return 0;
}
""")

add("c08_end_of_array_loop", "p.31 (2.5.8), p.102", "defined: p < a + 4 within one array", """
int main(void)
{
  int a[4] = {0, 1, 2, 3};
  int *p = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && p == a + i)
  CERASTES_DECREASES(4 - i)
  while (p < a + 4) {
    *p = 1;
    p += 1;
    i += 1;
  }
  return 0;
}
""", "the body stores 1 in the place of `*p += 1` (the values are not the point)")

add("c09_one_past_eq", "p.31 (2.5.8), p.101", "undefined: == with a one-past pointer of another object", """
int main(void)
{
  int x = 0;
  int y = 0;
  if (&x + 1 == &y) {
    return 1;
  }
  return 0;
}
""")

add("c10_one_past_eq_call", "p.32 (2.5.8)", "undefined: the same through a function", """
int compare(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q))
    CERASTES_ENSURES(cerastes_live(p) && cerastes_live(q))
{
  return p == q;
}

int main(void)
{
  int x = 0;
  int y = 0;
  return compare(&x + 1, &y);
}
""")

add("c11_two_stores", "p.32 (2.5.9)", "undefined: x modified twice unsequenced", """
int main(void)
{
  int x = 0;
  int y = (x = 3) + (x = 4);
  return x + y;
}
""")

add("c12_cond_stores", "p.33 (2.5.9)", "defined: a sequence point after the condition of ?:", """
int main(void)
{
  int x = 0;
  int y = ((x = 3) ? (x = 4) : (x = 5));
  CERASTES_CHECK(y == 4);
  CERASTES_CHECK(x == 4);
  return 0;
}
""")

add("c13_assign_calls", "p.33 (2.5.9)", "defined, nondeterministic: x is 3 or 4", """
int assign(int *p, int y)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == y && r == y)
{
  return *p = y;
}

int main(void)
{
  int x = 0;
  int s = assign(&x, 3) + assign(&x, 4);
  CERASTES_CHECK(s == 7);
  CERASTES_CHECK(x == 3 || x == 4);
  return 0;
}
""")

add("c14_indet_uchar", "p.34 (2.6.1)", "undefined in CH2O: a use of an indeterminate unsigned char", """
int main(void)
{
  unsigned char i;
  &i;
  return i + 0;
}
""")

add("c15_pointer_to_integer", "p.35 (2.6.2)", "undefined in CH2O: pointer to integer casts are not covered", """
#include <stdint.h>

int main(void)
{
  int x = 30;
  int y = 31;
  int *p = &x + 1;
  int *q = &y;
  intptr_t i = (intptr_t)p;
  intptr_t j = (intptr_t)q;
  return i == j;
}
""")

S2 = """
struct S {
  int a[3];
  int b[3];
};
"""

add("c16_member_eq_two_structs", "p.101 (6.3.1)", "defined: s1.a == s2.b, neither one past the end", S2 + """
int main(void)
{
  struct S s1 = {{0}, {0}};
  struct S s2 = {{0}, {0}};
  int e = s1.a == s2.b;
  CERASTES_CHECK(e == 0);
  return 0;
}
""", "locals in the place of the thesis's globals")

add("c17_member_eq_end_same", "p.101 (6.3.1)", "defined: s1.a == s1.b + 3, one object", S2 + """
int main(void)
{
  struct S s1 = {{0}, {0}};
  int *x = s1.a;
  int *y = s1.b;
  int e = x == y + 3;
  CERASTES_CHECK(e == 0);
  return 0;
}
""")

add("c18_member_eq_end_other", "p.101 (6.3.1)", "undefined: s1.a == s2.b + 3", S2 + """
int main(void)
{
  struct S s1 = {{0}, {0}};
  struct S s2 = {{0}, {0}};
  int e = s1.a == s2.b + 3;
  return e;
}
""")

add("c19_member_le_same", "p.101 (6.3.1)", "defined: s1.a <= s1.b", S2 + """
int main(void)
{
  struct S s1 = {{0}, {0}};
  int e = s1.a <= s1.b;
  CERASTES_CHECK(e == 1);
  return 0;
}
""", "Part P changes it")

add("c20_member_le_other", "p.101 (6.3.1)", "undefined: s1.a <= s2.a", S2 + """
int main(void)
{
  struct S s1 = {{0}, {0}};
  struct S s2 = {{0}, {0}};
  return s1.a <= s2.a;
}
""", "Part P must keep it reported")

add("c21_member_diff", "p.102 (6.3.2)", "undefined: s.a - s.b are two array objects", S2 + """
int main(void)
{
  struct S s = {{0}, {0}};
  int *x = s.a;
  int *y = s.b;
  return (int)(x - y);
}
""", "Part P must keep it reported")

add("c22_member_diff_ok", "p.102 (6.3.2)", "defined: (s.a + 3) - s.a", S2 + """
int main(void)
{
  struct S s = {{0}, {0}};
  int *x = s.a;
  int d = (int)((x + 3) - x);
  CERASTES_CHECK(d == 3);
  return 0;
}
""")

add("c23_add_overflow", "p.103 (6.3.3)", "undefined: a + 15 of int a[10]", """
int main(void)
{
  int a[10] = {0};
  int *p = a + 15;
  (void)p;
  return 0;
}
""")

add("c24_cast_aliasing", "p.103 (6.3.4)", "undefined: (short*)(void*)&x", """
int main(void)
{
  int x = 0;
  short *p = (short *)(void *)&x;
  return *p;
}
""")

add("c25_cast_misaligned", "p.103 (6.3.4)", "undefined: a misaligned int*", """
int main(void)
{
  int x = 0;
  int *p = (int *)((unsigned char *)&x + 1);
  return *p;
}
""")

for name, (page, verdict, note, body) in P.items():
    head = [f"// CH2O, {page}: {verdict}" + (f". Note: {note}" if note else ""), "#include <cerastes.h>",
            "#include <stdlib.h>"]
    (ROOT / f"{name}.c").write_text("\n".join(head) + "\n" + body)
print(len(P))
