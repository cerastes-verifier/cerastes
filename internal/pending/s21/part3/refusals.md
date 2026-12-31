# F5 refusal programs for the test-mutator (il-analyst-V, record 0087 item 4)

Measured on the tree with the check.cpp change (`cerastes verify`, C23): each is exit 2 with
`error #cerastes-unsupported_expression: an `owns_block` atom of something other than a pointer parameter, a pointer
reached from a parameter or a global through loads and members or, in an `ensures`, the result (decisions 0047 item 4,
0054 item 2) is not supported by "cerastes verify" (decision 0012)`, one diagnostic, at the invariant's atom.
The programs are probes: they free nothing, have no `expect:` lines, and C++ mode was not run.
The self-test holds the same six shapes (`ownsite_*`, selftest_cases124.inc).

## nested member `v->a.data` (p4_nested.c, line 15)
```c
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct in { int *data CERASTES_OWNING; };
struct outer { struct in a; int n; };
struct node { struct buf *next CERASTES_OWNING; int n; };

int f(void)
{
  struct outer *v CERASTES_OWNING = (struct outer *)calloc(1, sizeof(struct outer));
  if (v == NULL) { return 0; }
  struct outer **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->a.data == NULL || cerastes_owns_block(v->a.data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }

  return 0;
}
```

## two loads `v->next->data` (p5_twoloads.c, line 15)
```c
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct in { int *data CERASTES_OWNING; };
struct outer { struct in a; int n; };
struct node { struct buf *next CERASTES_OWNING; int n; };

int f(void)
{
  struct node *v CERASTES_OWNING = (struct node *)calloc(1, sizeof(struct node));
  if (v == NULL) { return 0; }
  struct node **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->next == NULL || v->next->data == NULL || cerastes_owns_block(v->next->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }

  return 0;
}
```

## local not `owning` (p6_notowning.c, line 15)
```c
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct in { int *data CERASTES_OWNING; };
struct outer { struct in a; int n; };
struct node { struct buf *next CERASTES_OWNING; int n; };

int f(void)
{
  struct buf *v = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) { return 0; }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }

  return 0;
}
```

## member not `owning` (p12_plainfield.c, line 15)
```c
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data; int n; };
struct in { int *data CERASTES_OWNING; };
struct outer { struct in a; int n; };
struct node { struct buf *next CERASTES_OWNING; int n; };

int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) { return 0; }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }

  return 0;
}
```

## `owning` parameter with its address taken (p13_ownparam.c, line 14)
```c
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct in { int *data CERASTES_OWNING; };
struct outer { struct in a; int n; };
struct node { struct buf *next CERASTES_OWNING; int n; };

int f(struct buf *v CERASTES_OWNING)
{
  if (v == NULL) { return 0; }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->data == NULL || cerastes_owns_block(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }

  return 0;
}
```

## `owns_block(v)` itself (one diagnostic; the base prints a second, at the clause, from the closure it adds) (p9_owning_taken_self.c, line 15)
```c
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct in { int *data CERASTES_OWNING; };
struct outer { struct in a; int n; };
struct node { struct buf *next CERASTES_OWNING; int n; };

int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) { return 0; }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || cerastes_owns_block(v))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }

  return 0;
}
```

# Added after question 2307 (the narrowing)
The same message text, exit 2, one diagnostic, at the CLAUSE (the column of `CERASTES_INVARIANT`): it comes from the atom the
encoder adds as the closure. These programs free their blocks after the loop, so a wrong admission shows as another outcome.
q1 and q3 print byte for byte what the frozen base 6a648313a2 prints; with `pv` removed (`v` not taken) both verify on the base.

## `owns(*v)` on an address-taken owner (q1_owns_star_v_f.c, line 15)
```c
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct in { int *data CERASTES_OWNING; };
struct outer { struct in a; int n; };
struct node { struct buf *next CERASTES_OWNING; int n; };

int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) { return 0; }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || cerastes_owns(*v))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }

  if (v != NULL) { free(v->data); free(v); }
  return 0;
}
```

## `owns(v->data)` on an address-taken owner (q3_owns_member_f.c, line 15)
```c
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct in { int *data CERASTES_OWNING; };
struct outer { struct in a; int n; };
struct node { struct buf *next CERASTES_OWNING; int n; };

int f(void)
{
  struct buf *v CERASTES_OWNING = (struct buf *)calloc(1, sizeof(struct buf));
  if (v == NULL) { return 0; }
  struct buf **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || cerastes_owns(v->data))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }

  if (v != NULL) { free(v->data); free(v); }
  return 0;
}
```

## `owns_block(v->next)`, the pointee of `next` having an owning member of its own (the closure adds `v->next->data`; the base prints a second diagnostic at the atom) (q6_member_with_closure_f.c, line 16)
```c
#include <cerastes.h>
#include <stdlib.h>
struct buf { int *data CERASTES_OWNING; int n; };
struct in { int *data CERASTES_OWNING; };
struct outer { struct in a; int n; };
struct node { struct buf *next CERASTES_OWNING; int n; };


int f(void)
{
  struct node *v CERASTES_OWNING = (struct node *)calloc(1, sizeof(struct node));
  if (v == NULL) { return 0; }
  struct node **pv = &v;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(v == NULL || v->next == NULL || cerastes_owns_block(v->next))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }

  if (v != NULL) { free(v->next); free(v); }
  return 0;
}
```
