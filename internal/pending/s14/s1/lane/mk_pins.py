# drafts for the pins Audit CB found missing; headers written from the audit and record 0077 item 11 before any run
import pathlib
S = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1')
K = S / 'test-mutator/KEEPS/tests/memory/negative'
B = (K / 'pred_keeps_reject_not_built.c').read_text().split('\n')
clause = next(i for i, s in enumerate(B) if s.startswith('  CERASTES_KEEPS('))
HEAD = ['// mode: c23, c++20', '// twin: tests/memory/pred_loop_dispose.c']
PRE = '// Written from Audit CB of S14 (should-fix 2) and record 0077 item 11 before its first run; one rejection'

def emit(name, tag, pins, body, mark='// <- here'):
    body = list(body)
    n = [i for i, s in enumerate(body) if mark in s]
    assert len(n) == 1, (name, n)
    head = ['', *HEAD, '// Pins: ' + pins, PRE]
    head[0] = f'// expect: rejected {tag} @ L{len(head) + n[0] + 1}'
    (K / (name + '.c')).write_text('\n'.join(head + body))

body = B[5:]
at = clause - 5

def with_clause(text, before=()):
    b = list(body)
    b[at] = '  ' + text + '  // <- here'
    b[at - 2:at - 2] = list(before)
    return b

emit('pred_keeps_reject_one_argument', 'cerastes-unsupported_expression',
     '`CERASTES_KEEPS` with one argument', with_clause('CERASTES_KEEPS(true)'))

b = list(body)
del b[at]
i = next(k for k, s in enumerate(b) if s.startswith('  CERASTES_UNFOLD(stack(s));'))
b[i + 1:i + 1] = ['  CERASTES_KEEPS()  // <- here', '  if (s == NULL) {', '    return 0;', '  }']
emit('pred_keeps_reject_not_a_loop', 'attr_requires_iteration_statement',
     'the clause on a statement that is no loop (an `if`)', b)

b = list(body)
del b[at]
i = next(k for k, s in enumerate(b) if s == '  int i = 0;')
b[i:i] = ['  CERASTES_KEEPS()  // <- here']
emit('pred_keeps_reject_on_declaration', 'wrong_entity_for_attribute',
     'the clause on a declaration', b)

b = list(body)
del b[at]
i = next(k for k, s in enumerate(b) if s == '    i++;')
b[i:i] = ['    i = cerastes_whole(i);  // <- here']
emit('pred_keeps_reject_whole_in_code', 'cerastes-spec_call_in_code',
     '`cerastes_whole` in ordinary code', b)

for name, line, pins in (
        ('pred_keeps_reject_define_keeps', '#define keeps invariant  // <- here', 'a `#define` of `keeps`'),
        ('pred_keeps_reject_undef_whole', '#undef cerastes_whole  // <- here', 'an `#undef` of `cerastes_whole`')):
    b = list(body)
    del b[at]
    i = next(k for k, s in enumerate(b) if s == '#include <stdlib.h>')
    b[i + 1:i + 1] = [line]
    emit(name, 'cerastes-annotation_macro_changed', pins, b)

emit('pred_keeps_reject_part_not_taken', 'cerastes-unsupported_annotation',
     'a part of the condition that the clause does not take (a comparison with the address of an element)',
     with_clause('CERASTES_KEEPS(&b[1] == q, true)', before=['  int b[2] = {0, 0};', '  int *q = b;', '  (void)q;']))

emit('pred_keeps_reject_part_not_integer', 'cerastes-unsupported_annotation',
     'a part of no integer, `bool` or sequence type (a pointer chosen by `?:`)',
     with_clause('CERASTES_KEEPS((nodes_count(n) > 0 ? n : head) != NULL, true)'))
