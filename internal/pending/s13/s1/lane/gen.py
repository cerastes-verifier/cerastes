"""The mutation lane's twins: one program per nested row kind that no must-fail test made fail."""
from pathlib import Path
D=Path(__file__).resolve().parent/'F/tests/memory/negative'
NODE='''struct node {
  CERASTES_OWNING struct node *next;
  int value;
};
'''
REC='''struct rec {
  int id;
};

struct node {
  CERASTES_OWNING struct node *next;
  CERASTES_OWNING struct rec *data;
};
'''
def test(name,cat,twin,pins,body):
    src=f'''// expect: error {cat} @ L@@
// mode: c23, c++20
// twin: {twin}
// Pins: {pins}
#include <cerastes.h>
#include <stdlib.h>

{body}'''
    lines=src.split('\n')
    at=[i for i,l in enumerate(lines,1) if l.endswith('// <- here')]
    assert len(at)==1
    lines=[l.replace('@@',str(at[0])) for l in lines]
    (D/name).write_text('\n'.join(lines))
def second(stmts,extra=''):
    return NODE+'''
struct stack {
  CERASTES_OWNING struct node *head;
};
'''+extra+'''
void stack_second(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  struct node *m = n->next;
  if (m != NULL) {
'''+stmts+'''  }
}  // <- here
'''
def payload(stmts,extra=''):
    return REC+extra+'''
void second_record(struct node *n)
    CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
    CERASTES_ENSURES(n == NULL || cerastes_owns_block(n))
{
  struct node *m = n->next;
  if (m != NULL) {
'''+stmts+'''  }
}  // <- here
'''
TW1='tests/memory/own_list_fold_two_deep_missing.c'
TW2='tests/memory/own_deep_payload_second.c'
test('own_deep_second_cell_given.c','permission',TW1,
  "0073 item 17, the nested cell row: the callee takes the second node's `value` cell and does not give it back, so the node's block is held and one of its cells is not",
  second('    m->value = 1;\n    take_value(&m->value);\n','''
void take_value(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  *p = 2;
}
'''))
test('own_deep_third_live_taken.c','permission',TW1,
  "0073 item 17, the nested liveness row: the callee keeps a part of the third node's liveness, so at the return the nested fold of the second node does not hold the whole liveness of its link",
  second('    m->value = 1;\n    struct node *k = m->next;\n    if (k != NULL) {\n      keep_live(k);\n    }\n','''
void keep_live(struct node *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
}
'''))
test('own_deep_payload_live_taken.c','permission',TW2,
  "0073 item 17, the nested payload liveness row: the callee keeps a part of the liveness of the second node's record",
  payload('    struct rec *d = m->data;\n    if (d != NULL) {\n      keep_live(d);\n    }\n','''
void keep_live(struct rec *p)
    CERASTES_REQUIRES(cerastes_live(p))
{
  (void)p;
}
'''))
test('own_deep_payload_second_unset.c','uninitialized',TW2,
  "0073 item 17, the nested payload flag row: the second node's record is replaced by one whose `id` was never written",
  payload('    struct rec *d = (struct rec *)malloc(sizeof(struct rec));\n    if (d == NULL) {\n      abort();\n    }\n    free(m->data);\n    m->data = d;\n'))
test('own_deep_third_record_shared.c','permission',TW2,
  "0073 item 17, the nested payload block row: the second node's record is freed and `m->data` is set to the third node's record, so the third node's fold takes it first",
  payload('    struct node *k = m->next;\n    if (k != NULL) {\n      free(m->data);\n      m->data = k->data;\n    }\n'))
