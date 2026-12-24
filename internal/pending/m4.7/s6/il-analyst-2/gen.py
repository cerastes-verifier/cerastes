# gen.py: S64. Takes cerastes's emission base.vpr and writes fix/*.vpr: the strict pair row between nodes(a) and marks(b)
# replaced by item 22's weak row (a != b) || (a == null), and probes built on it.
import re, sys
D = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/il-analyst-2'
src = open(D + '/base.vpr').read().split('\n')
pair = re.compile(r'^(\s*)assert (\S+) != (\S+)$')
def weaken(lines):
    out, n = [], 0
    for i, l in enumerate(lines):
        m = pair.match(l)
        if m and m.group(3) != 'null' and i >= 2 and 'P_marks' in lines[i - 2] and lines[i - 1].strip().endswith('== write)'):
            ind, a, b = m.groups()
            l = f'{ind}assert ({a} != {b}) || ({a} == null)'
            n += 1
        out.append(l)
    return out, n
weak, n = weaken(src)
print('pair rows weakened:', n)
open(D + '/fix/weak.vpr', 'w').write('\n'.join(weak))
# false probes: a nondeterministic `assert false` at the start of each body and after each call of a method with instances
def probes(lines):
    out, k, decl, cur = [], 0, [], None
    body_started = False
    for i, l in enumerate(lines):
        m = re.match(r'^method (f_\w+?)\(', l)
        if m:
            cur, body_started = m.group(1), False
        out.append(l)
        name = cur or ''
        if not name or name.endswith('__wf') or re.match(r'f_(malloc|abort|free)__', name):
            continue
        def probe(where):
            nonlocal k
            ind = '  '
            k += 1
            out.append(f'{ind}var nd{k}: Bool // probe {k}: {where} of {name}')
            out.append(f'{ind}if (nd{k}) {{ assert false }}')
        if not body_started and l.strip() == 'label l_end':
            pass
        # start of the body: after the `p_x := ` copies
        if not body_started and re.match(r'^\s*(assert|t__\d+ :=|unfold|fold|v_\w+ :=)', l) and not re.match(r'^\s*v_\w+ := p_\w+$', l):
            out.pop()
            probe('start')
            out.append(l)
            body_started = True
        if re.match(r'^\s*(t__\d+ := )?f_\w+__\d+\(.*\)$', l):
            probe('after a call')
    return out, k
p, k = probes(weak)
print('probes:', k)
open(D + '/fix/weak_probes.vpr', 'w').write('\n'.join(p))
