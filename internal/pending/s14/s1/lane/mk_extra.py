import pathlib
S = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1')
D = S / 'test-mutator-d'
K = S / 'test-mutator/KEEPS/tests/memory/negative'
def mk(probe, name, line, pins):
    L = (D / 'probes' / (probe + '.c')).read_text().split('\n')
    assert L[0].startswith('// expect:') and L[3].startswith('// Pins:') and L[4].startswith('// Pre-registered'), L[:5]
    assert 'CERASTES_KEEPS' in L[line - 1], (name, L[line - 1])
    L[0] = f'// expect: rejected cerastes-unsupported_annotation @ L{line}'
    L[3] = '// Pins: ' + pins
    L[4] = '// From record 0077 item 11 and the reader\'s forms (edg-backend-b/keeps-forms.md, S14 Commit 2b); written after a front-end probe of the frozen build; one rejection'
    (K / (name + '.c')).write_text('\n'.join(L))
mk('old_param_getter', 'pred_keeps_reject_old_param_getter', 56,
   'R10: a getter\'s entry value under `cerastes_old_value` in the clause (over a parameter, so that no invariant rule refuses it first)')
mk('requires_more', 'pred_keeps_reject_requires_more', 62,
   'R7: a getter whose `requires` holds more than the one instance')
mk('forall', 'pred_keeps_reject_forall', 63, 'R9: a `cerastes_forall` in the clause')
o = K / 'pred_keeps_reject_old_getter.c'
L = o.read_text().split('\n')
assert L[3].startswith('// Pins: R10')
L[3] = '// Pins: the entry value of a getter over a local under `cerastes_old_value`: record 0070 item 9\'s refusal comes before the clause\'s own (R10 is pinned by pred_keeps_reject_old_param_getter.c)'
o.write_text('\n'.join(L))
