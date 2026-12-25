import pathlib
S = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1')
D = S / 'test-mutator-d'
B = (S / 'test-mutator/KEEPS/tests/memory/negative/pred_keeps_reject_not_built.c').read_text()
lines = B.split('\n')
base = lines[55]
assert 'CERASTES_KEEPS' in base
def put(name, clause, edits=()):
    t = B.replace(base, '  ' + clause + '  // <- here')
    for a, b in edits:
        assert a in t, (name, a)
        t = t.replace(a, b, 1)
    (D / 'probes' / (name + '.c')).write_text(t)
old_ens = 'CERASTES_ENSURES(r, stack(s) && stack_count(s) == cerastes_old_value(stack_count(s)) && r == stack_count(s))'
put('old_param_getter', 'CERASTES_KEEPS(cerastes_old_value(stack_count(s)) >= 0, true)')
put('old_then', 'CERASTES_KEEPS(true, cerastes_old_value(stack_count(s)) >= 0)')
put('whole_of_head', 'CERASTES_KEEPS(true, cerastes_whole(nodes_count(head)) >= 0)')
put('whole_of_expr', 'CERASTES_KEEPS(true, cerastes_whole(nodes_count(n) + 1) >= 0)')
put('whole_twice', 'CERASTES_KEEPS(true, cerastes_whole(cerastes_whole(nodes_count(n))) >= 0)')
put('forall', 'CERASTES_KEEPS(cerastes_forall(int k, 0 <= k && k < i, k >= 0), true)')
put('unfolding', 'CERASTES_KEEPS(cerastes_unfolding(nodes(n), n == NULL ? 0 : n->value) >= 0, true)')
put('one_arg', 'CERASTES_KEEPS(true)')
put('mixed_read', 'CERASTES_KEEPS(nodes_count(n) >= 0 && s->head != NULL, true)')
put('cursor_null_test', 'CERASTES_KEEPS(n != NULL, true)')
put('ternary', 'CERASTES_KEEPS(i > 0 ? nodes_count(n) >= 0 : true, true)')
# a cursor that is a parameter, with the entry value of its getter
P = '''// expect: rejected cerastes-unsupported_annotation @ L%d
// mode: c23, c++20
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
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

void walk(struct node *n)
    CERASTES_REQUIRES(nodes(n))
{
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(cerastes_old_value(nodes_count(n)) >= 0, true)  // <- here
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
  }
}
'''
line = P.split('\n').index('  CERASTES_KEEPS(cerastes_old_value(nodes_count(n)) >= 0, true)  // <- here') + 1
(D / 'probes' / 'old_param_cursor.c').write_text(P % line)
# R7: the getter's requires is more than the one instance
put('requires_more', 'CERASTES_KEEPS(nodes_count_pos(n) >= 0, true)',
    edits=[('CERASTES_PREDICATE bool stack(struct stack *s)\n{', 'CERASTES_PURE int nodes_count_pos(struct node *n)\n    CERASTES_REQUIRES(nodes(n) && n != NULL)\n{\n  return cerastes_unfolding(nodes(n), n->value);\n}\n\nCERASTES_PREDICATE bool stack(struct stack *s)\n{')])
# R3: do ... while (0)
t = B.replace('  while (n != NULL) {\n    CERASTES_UNFOLD(nodes(n));\n    n = n->next;\n    i++;\n  }\n', '  do {\n    i = i;\n  } while (0);\n')
assert t != B
(D / 'probes' / 'do_while_zero.c').write_text(t)
put('forall', 'CERASTES_KEEPS(cerastes_forall(nonneg_at, z, m), true)',
    edits=[('struct stack {', 'CERASTES_PURE bool nonneg_at(size_t k, const int *a, size_t n)\n{\n  return !(k < n) || a[k] >= 0;\n}\n\nstruct stack {'),
           ('  CERASTES_UNFOLD(stack(s));\n', '  int z[3] = {0, 0, 0};\n  size_t m = 3;\n  CERASTES_UNFOLD(stack(s));\n')])
dw = (S / 'test-mutator/KEEPS/tests/memory/negative/pred_keeps_reject_do_while.c').read_text()
a = dw.replace('  } while (i < 1);', '  } while (0);')
assert a != dw
(D / 'probes' / 'do_while_zero.c').write_text(a)
