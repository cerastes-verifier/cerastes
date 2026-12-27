import re
D = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3/build/m4.5e3/s1/test-mutator/carriers'

def parts(name):
    """(the `#include` and pure functions, {function name: its text})"""
    s = open(f'{D}/{name}').read()
    body = s[s.index('#include <cerastes.h>'):]
    starts = [m.start() for m in re.finditer(r'^(?:int|void) \w+\(', body, re.M)]
    fns = {}
    for a, b in zip(starts, starts[1:] + [len(body)]):
        t = body[a:b].rstrip('\n') + '\n'
        fns[re.match(r'\w+ (\w+)', t).group(1)] = t
    return body[:starts[0]].rstrip('\n') + '\n', fns

def write(out, header, errors, pre, fns):
    """errors: [(category, function index or text to find)]; `// <- here` marks the lines, in the order of `errors`"""
    body = pre + '\n' + '\n'.join(fns)
    n_head = len(errors) + len(header)
    lines = body.split('\n')
    at = [n_head + 1 + next(i for i, x in enumerate(lines) if x.endswith(mark)) for _, mark in errors] if errors else []
    top = [f'// expect: error {c} @ L{l}' for (c, _), l in zip(errors, at)]
    open(f'{D}/land/{out}', 'w').write('\n'.join(top + header) + '\n' + body)

pre, f = parts('forall_carrier_tie.c')
write('forall_wf_tie.c', [
    '// expect: verified',
    '// mode: c23, c++20',
    "// Pins: 0061 item 7 (b), 0082 item 11: a well-formedness tie is the read of its own root at its own slot; `tie_first` needs the first quantified slot, `tie_last` the last, `tie_formal` its own pointer's ghost (a tie one slot off, or to the other pointer's ghost, reports an `overflow` here)",
], [], pre, [f['tie_first'], f['tie_last'], f['tie_formal']])
pre, f = parts('forall_carrier_tie.c')
pre_w = pre
write('forall_wf_tie_wrong.c', [
    '// mode: c23, c++20',
    '// twin: tests/memory/forall_wf_tie.c',
    "// Pins: 0061 item 7 (b), 0082 item 11: `a[0]` is tied to `a`'s ghost, which has no upper bound; a tie to `b`'s ghost at `b`'s slot would bound it and nothing would be reported",
], [('overflow', '// <- here')], pre_w, [f['tie_formal_wrong']])
pre, f = parts('forall_carrier_state.c')
write('forall_wf_state_wrong.c', [
    '// mode: c23, c++20',
    '// twin: tests/memory/ptr_spec_wf_ties.c',
    "// Pins: 0061 item 7, 0082 item 11: the rows of an `ensures` in the well-formedness method read the post-state ghost; with the pre-state ghost the `requires` would prove them: one `overflow` at `wide`'s ensures, one `permission` at `guarded`'s (`b[i]` is read where `a[0] > 0` and no atom holds `b[i]`)",
], [('overflow', 'cerastes_forall(succ_ok, a, n))  // <- here'), ('permission', 'b, n))  // <- here')], pre, [f['wide'], f['guarded']])
pre, f = parts('forall_carrier_root.c')
write('forall_unindexed_root_wrong.c', [
    '// mode: c23, c++20',
    '// twin: tests/memory/forall_unindexed_read.c',
    '// Pins: 0061 item 7, 0082 item 11: a read the binder does not index has its own root; `a[r]` read through `b` proves `a[i] <= a[r]` from the value `b[0]` holds',
], [('postcondition', 'return 0;  // <- here')], pre, [f['from_contract'].replace('  return 0;\n', '  return 0;  // <- here\n')])
pre, f = parts('forall_carrier_root_loop.c')
write('forall_unindexed_root_loop_wrong.c', [
    '// mode: c23, c++20',
    '// twin: tests/memory/forall_max_index.c',
    '// Pins: 0061 item 9, 0082 item 11: the loop form of forall_unindexed_root_wrong.c (`a[m]` read through `b`)',
], [('invariant-preserved', 'b[0] == 100)  // <- here')], pre, [f['from_loop'].replace('b[0] == 100)\n', 'b[0] == 100)  // <- here\n')])
