// expect: rejected cerastes-preprocessor_state_change @ L40
// expect: rejected cerastes-preprocessor_state_change @ L41
// expect: rejected cerastes-preprocessor_state_change @ L47
// expect: rejected cerastes-preprocessor_state_change @ L48
// expect: rejected cerastes-preprocessor_state_change @ L52
// expect: rejected cerastes-preprocessor_state_change @ L53
// expect: rejected cerastes-preprocessor_state_change @ L54
// expect: rejected cerastes-preprocessor_state_change @ L56
// expect: rejected cerastes-preprocessor_state_change @ L68
// expect: rejected cerastes-preprocessor_state_change @ L72
// expect: rejected cerastes-preprocessor_state_change @ L77
// mode: c23, c++20
// twin: tests/annotations/pp_pragma_in_comment_string.c
// Pins: 0074 item 18: `__COUNTER__` and `_Pragma` inside each annotation macro of <cerastes.h> that takes an argument are refused at their token. CERASTES_CHECK and CERASTES_GHOST have their own tests (negative/pp_counter_check.c, pp_counter_ghost.c, pp_pragma_check.c, pp_pragma_ghost.c). The events reader is a second net behind the scan here
// Pre-registered from record 0074 item 18 before the code
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PURE cerastes_seq(int) node_values(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_DECREASES(nodes(n))
{
  return cerastes_unfolding(nodes(n), n == NULL ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n->value), node_values(n->next)));
}

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

int pre_post(int x)
    CERASTES_PRE(x > __COUNTER__)
    CERASTES_POST(r, r >= __COUNTER__)
{
  return x;
}

bool nodes_has_zero(struct node *head)
    CERASTES_REQUIRES(nodes(head) _Pragma("push_macro(\"N\")"))
    CERASTES_ENSURES(r, nodes(head) && __COUNTER__ >= 0)
{
  struct node *n = head;
  bool found = false;
  CERASTES_INVARIANT(nodes(n) _Pragma("push_macro(\"N\")"))
  CERASTES_DECREASES(cerastes_seq_len(node_values(n)) _Pragma("push_macro(\"N\")"))
  CERASTES_KEEPS(true, true _Pragma("push_macro(\"N\")"))
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n) _Pragma("push_macro(\"N\")"));
    if (n->value == 0) {
      found = true;
    }
    n = n->next;
  }
  return found;
}

struct node *no_nodes(void)
    CERASTES_ENSURES(r, nodes(r))
{
  CERASTES_FOLD(nodes(NULL) _Pragma("push_macro(\"N\")"));
  return NULL;
}

void owns_two(CERASTES_OWNING_N(2 _Pragma("push_macro(\"N\")")) int *p)
{
  (void)p;
}

CERASTES_LEMMA(void lm(void) { _Pragma("push_macro(\"N\")") })
