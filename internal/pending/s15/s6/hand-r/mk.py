# Hand texts of table T-R: take the Viper of a program WITHOUT `const` (S/il-analyst-L/probes/vpr/r<n>.vpr, frozen base) and give the
# element leaves named in CONST their const share where record 0078 item 10 as amended states it.  Writes <name>.vpr into this folder.
import re
import sys

D = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s6'
V = D + '/il-analyst-L/probes/vpr/'
H = D + '/hand-r/'


def match(s, i):
    # index after the parenthesis that closes the one at s[i]
    depth = 0
    while True:
        if s[i] == '(':
            depth += 1
        elif s[i] == ')':
            depth -= 1
            if depth == 0:
                return i + 1
        i += 1


def const_receivers(line, const):
    # every `loc(member(loc(B, I), M), 0)` of the line with M in const, as (start, end)
    out = []
    for m in re.finditer(r'loc\(member\(loc\(', line):
        a = m.start()
        b = match(line, a + 3)
        t = line[a:b]
        mm = re.search(r', (\d+)\), 0\)$', t)
        if mm and int(mm.group(1)) in const:
            out.append((a, b))
    return out


def half_accs(line, const):
    # `acc(R.v_int)` and `acc(R.d_int)` over a const leaf receiver R take `write / 2`
    for a, b in reversed(const_receivers(line, const)):
        if line[max(0, a - 4):a] == 'acc(' and re.match(r'\.[vd]_int\)', line[b:]):
            line = line[:b + 6] + ', write / 2' + line[b + 6:]
    return line


def methods(s):
    # (header text, body text) pieces; a piece starts at `method ` or `// ` at column 0
    parts = re.split(r'(?m)^(?=method |// |function |predicate )', s)
    return parts


def mname(p):
    m = re.match(r'method (\w+)', p)
    return m.group(1) if m else None


def quant(base, n, m):
    R = f'loc(member(loc(block_of({base}), k), {m}), 0)'
    return R, f'forall k: Int :: {{ {R} }} ((0 <= k) && (k < {n})) ==> '


def fz_method(const):
    out = '\nmethod fz_carr(r: Ref, n: Int)\n'
    for kind in ('req', 'ens', 'val'):
        for m in const:
            R, q = quant('r', 'n', m)
            for f in ('v_int', 'd_int'):
                if kind == 'req':
                    out += f'  requires {q}acc({R}.{f})\n'
                elif kind == 'ens':
                    out += f'  ensures {q}acc({R}.{f}, write / 2)\n'
                else:
                    out += f'  ensures {q}({R}.{f} == old({R}.{f}))\n'
    return out + '  decreases\n{\n}\n'


def exit_rows(p, const):
    # before the exit's liveness row, one exact row per const leaf and array: the row that sees a short freeze
    lines = p.split('\n')
    out = []
    bases = []
    for i, l in enumerate(lines):
        m = re.match(r'(\s*)assert forall k: Int :: \{ loc\(member\(loc\(block_of\((\w+)\), k\), (\d+)\), 0\) \} '
                     r'\(\(0 <= k\) && \(k < (\d+)\)\) ==> acc\(', l)
        if m and int(m.group(3)) in const:
            key = (m.group(2), m.group(3), m.group(4))
            if key not in bases:
                bases.append(key)
        if re.match(r'\s*assert perm\(lvloc\(block_of\(\w+\)\)\.lv\) == write$', l) and bases:
            for base, mem, n in bases:
                R, q = quant(base, n, mem)
                out.append(f'  assert {q}(perm({R}.v_int) == write / 2)')
            bases = []
        elif not l.startswith('  assert forall') and not re.match(r'\s*assert perm\(lvloc', l):
            bases = []
        out.append(l)
    return '\n'.join(out)


def after_init(p, base, leaves, call):
    # put `call` after the `leaves`-th flag store that follows the allocation of `base`
    a = p.index(f'  {base} := alloc_')
    i = a
    for _ in range(leaves):
        i = p.index('.d_int := true\n', i + 1)
    j = p.index('\n', i) + 1
    return p[:j] + call + p[j:]


def build(name, src, const, freezes=(), skip_half=(), edit=None):
    # freezes: (method, local, leaves stored by the initializer, call text); skip_half: (method, regex) lines left at `write`
    s = open(V + src + '.vpr').read()
    out = []
    for p in methods(s):
        n = mname(p)
        if n is not None and not n.startswith('alloc_'):
            lines = p.split('\n')
            for k, l in enumerate(lines):
                if any(n.startswith(mm) and re.search(rx, l) for mm, rx in skip_half):
                    continue
                lines[k] = half_accs(l, const)
            p = '\n'.join(lines)
            for meth, base, leaves, call in freezes:
                if n == meth:
                    p = after_init(p, base, leaves, call)
            p = exit_rows(p, const)
        out.append(p)
    s = ''.join(out)
    if freezes:
        s += fz_method(const)
    if edit:
        s = edit(s)
    open(H + name + '.vpr', 'w').write(s)


def in_method(name, fn):
    def go(s):
        parts = methods(s)
        for k, p in enumerate(parts):
            if mname(p) == name:
                parts[k] = fn(p)
                return ''.join(parts)
        raise KeyError(name)
    return go


def chain(*fs):
    def go(s):
        for f in fs:
            s = f(s)
        return s
    return go


def before_end(name, text):
    # before the last `goto l_end` of the method (its end), or before `label l_end`
    def fn(p):
        i = p.rfind('  res := ')
        if i < 0:
            i = p.rfind('  label l_end')
        return p[:i] + text + p[i:]
    return in_method(name, fn)


def vac(*names):
    return chain(*[before_end(n, '  assert false\n') for n in names])


def const_store(name, base, idx, mem=0):
    # a store into a const leaf, with the store's own row
    t = f'loc(member(loc(block_of({base}), {idx}), {mem}), 0)'
    text = (f'  assert !((perm({t}.v_int) != write) || (perm({t}.d_int) != write))\n'
            f'  {t}.v_int := 9\n')
    return before_end(name, text)
