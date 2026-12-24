#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
void f(struct node *n, unsigned r) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{ struct node *m = n->next; if (m != NULL) m->value = 1; unsigned v0 = 0U; unsigned v1 = 0U; unsigned v2 = 0U; unsigned v3 = 0U; unsigned v4 = 0U; unsigned v5 = 0U; unsigned v6 = 0U; unsigned v7 = 0U; unsigned v8 = 0U; unsigned v9 = 0U; unsigned v10 = 0U; unsigned v11 = 0U; unsigned v12 = 0U; unsigned v13 = 0U; unsigned v14 = 0U; unsigned v15 = 0U; unsigned v16 = 0U; unsigned v17 = 0U; unsigned v18 = 0U; unsigned v19 = 0U; unsigned v20 = 0U; unsigned v21 = 0U; unsigned v22 = 0U; unsigned v23 = 0U; unsigned v24 = 0U; unsigned v25 = 0U;
  unsigned i = 0U;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(i <= r)
  CERASTES_DECREASES(r - i)
  while (i < r) { v0 = (v25 ? (v24 ? (v23 ? (v22 ? (v21 ? (v20 ? (v19 ? (v18 ? (v17 ? (v16 ? (v15 ? (v14 ? (v13 ? (v12 ? (v11 ? (v10 ? (v9 ? (v8 ? (v7 ? (v6 ? (v5 ? (v4 ? (v3 ? (v2 ? (v1 ? (v0 ? i : v0) : v1) : v2) : v3) : v4) : v5) : v6) : v7) : v8) : v9) : v10) : v11) : v12) : v13) : v14) : v15) : v16) : v17) : v18) : v19) : v20) : v21) : v22) : v23) : v24) : v25); take(n); i++; }
}
