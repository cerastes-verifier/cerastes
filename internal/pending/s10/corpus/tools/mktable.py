# Writes internal/pending/s10/corpus/table.md from the bench's logs (parsed by table.py) and the judgments below.
import json, re, sys, os, collections
ch2o = json.load(open(sys.argv[1]))
ports = json.load(open(sys.argv[2]))
portdir = sys.argv[3]
out = sys.argv[4]

J2 = {4: 'main not of a specified form', 9: 'object used outside its lifetime', 10: 'value of a dead pointer used',
      11: 'indeterminate value used', 12: 'indeterminate value used', 13: 'indeterminate value used', 14: 'negative zero',
      15: 'incompatible declarations', 21: 'uninitialized object read', 33: 'string literal modified',
      35: 'unsequenced side effects', 36: 'result not representable', 39: 'call that does not fit the function',
      41: 'call through an incompatible type', 43: 'subscript out of range', 45: 'division by zero',
      46: 'pointer arithmetic out of the object', 47: 'one-past pointer dereferenced', 48: 'difference of unrelated pointers',
      50: 'difference not representable', 51: 'shift count out of range', 52: 'left shift of a negative value or overflow',
      53: 'ordering of unrelated pointers', 66: 'qualified function type', 71: '_Noreturn function returns',
      79: 'declarations of one function disagree', 83: 'array initializer malformed', 84: 'no or two definitions',
      88: 'value of a call that reached } used', 89: 'tentative definition of an incomplete type'}

RIGHT = {
 'abort.c': 'abort() ends the program; defined (C23 7.24.4.1)',
 'j014': "no negative zero: two's complement (C23 6.2.6.2)",
 'j015a.c': 'c++20 only: an overload (C23 mode refuses)',
 'j079d.c': 'c++20 only: an overload (C23 mode refuses)', 'j079e.c': 'c++20 only: an overload', 'j079i.c': 'c++20 only: an overload',
 'j015d-link2.c': 'right as one file; its partner is refused', 'j039e-link2.c': 'right as one file; its partner is refused',
 'j041b-link2.c': 'right as one file; its partner is refused', 'j041c-link2.c': 'right as one file; its partner is refused',
 'j041d-link2.c': 'right as one file; its partner is refused', 'j084f-link1.c': 'right as one file; its partner is refused',
 'j050a.c': 'the wrong branch is dead where ptrdiff_t is not int (LP64)',
}
WRONG = {
 'j004c.c': 'F-corpus-02: reserved identifier _main (C23 7.1.3); translation time',
 'j004d.c': 'F-corpus-01: void main; ill-formed in C++, clang rejects in C',
 'j066a.c': 'F-corpus-02: c23 only (C++ ignores the qualifier); translation time',
 'j066c.c': 'F-corpus-02: c23 only (C++ ignores the qualifier); translation time',
 'j066d.c': 'F-corpus-01: constraint, gcc and clang reject',
 'j083a.c': 'F-corpus-01: constraint, gcc and clang reject',
 'j089b.c': 'F-corpus-02: c23 (c++20 refuses); translation time',
 'j089c.c': 'F-corpus-02: c23; doubtful (the composite type is complete)',
}
OTHERWISE = {
 'chucky.c': 'errors come from the missing contract (c++20 also says unsequenced); with a contract: unsequenced, both modes',
 'j035e.c': 'errors come from the missing contract, not from the unsequenced writes',
}
NOTE = {'int_regehr3.c': 'the standard makes it implementation-defined; stricter rule',
        'j052a.c': "defined in C++20; C's rule in both modes, as the page says", 'j052b.c': "defined in C++20; C's rule in both modes"}

def verdict(v):
    v = re.sub(r'\s*\(status.*$', '', v)
    v = re.sub(r' note: built with[^()]*', '', v)
    if v.startswith('verified'):
        return 'verified'
    if v.startswith('not measured') or v.startswith('TOOL'):
        return v.split(':')[0]
    if v.startswith('refused'):
        tags = []
        for t, l in re.findall(r'(#\d+|cerastes-\w+)[^@,]*(?:\([^@]*\))?\s*@ L(\d+)', v):
            t = t.replace('cerastes-', '')
            if (t, l) not in tags:
                tags.append((t, l))
        if not tags:
            return 'refused (nothing to verify)' if 'nothing' in v else 'refused (other)'
        return f'refused {tags[0][0]}@{tags[0][1]}' + (' ..' if len(tags) > 1 else '')
    if v.startswith('error'):
        e = re.findall(r'([a-z-]+) @ L(\d+)', v)
        seen = []
        for c, l in e:
            if f'{c}@{l}' not in seen:
                seen.append(f'{c}@{l}')
        return ' '.join(seen[:3]) + (' ..' if len(seen) > 3 else '')
    return v[:40]

def native(r):
    n = r['native']
    if not n:
        return 'no main'
    parts = []
    for k in ('c', 'c++'):
        s = n.get(k)
        if s is None:
            continue
        m = re.search(r'\b(asan|ubsan) (.*?)(?: @ L(\d+))?(?: \[|$)', s)
        if m:
            d = f"{m.group(1)} {m.group(2)[:28].strip()}" + (f"@{m.group(3)}" if m.group(3) else '')
        elif s.startswith('clean'):
            d = 'clean'
        elif s.startswith('build failed'):
            d = 'no build'
        elif 'SIGABRT' in s:
            d = 'abort()'
        else:
            d = s[:24]
        parts.append(d)
    if not parts:
        return '-'
    return parts[0] if len(set(parts)) == 1 else parts[0] + ' / c++ ' + parts[-1]

def cell(s):
    return s.replace('|', '/')

def classify_ch2o(name, c, p, summary):
    if 'verified' in (c, p):
        if name in WRONG:
            return '**VERIFIED AND WRONG** ' + WRONG[name]
        key = name if name in RIGHT else name[:4]
        assert key in RIGHT, name
        return 'verified: the program is right (' + RIGHT[key] + ')'
    both = (c, p)
    if any(not x.startswith(('refused', 'not measured', 'TOOL')) for x in both):
        if name in OTHERWISE:
            return 'reported otherwise (' + OTHERWISE[name] + ')'
        return 'reported' + (f' ({NOTE[name]})' if name in NOTE else '')
    if any(x.startswith('not measured') for x in both):
        return 'not measured'
    if any(x.startswith('TOOL') for x in both):
        return 'TOOL FAILURE'
    return 'refused'

def head(path):
    first = open(path).read().split('\n')
    for l in first:
        m = re.match(r'// Wrong, at line (\d+): (.*)\.$', l)
        if m:
            return int(m.group(1)), m.group(2)
        if l.startswith('// CONTROL'):
            return None, l[3:].rstrip('.')
    raise AssertionError(path)

PORT_NOTES = {}
pn = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'portnotes.json')
if os.path.exists(pn):
    PORT_NOTES = json.load(open(pn))

def rows_ch2o():
    rows = []
    for r in ch2o:
        name = os.path.basename(r['path'])
        folder = 'undefined' if '/undefined/' in r['path'] else 'ellison'
        c, p = verdict(r['verify'].get('c23', '-')), verdict(r['verify'].get('c++20', '-'))
        m = re.match(r'j(\d+)', name)
        says = name[:-2].replace('_', ' ') if folder == 'undefined' else f"J.2({int(m.group(1))})" + (f" {J2[int(m.group(1))]}" if int(m.group(1)) in J2 else '')
        cls = classify_ch2o(name, c, p, r['summary'])
        rows.append((folder, name[:-2], says, c, '=' if p == c else p, native(r), cls))
    return rows

def rows_ports():
    rows = []
    for r in ports:
        name = os.path.basename(r['path'])
        line, what = head(os.path.join(portdir, name))
        raw = {m: r['verify'].get(m, '-') for m in ('c23', 'c++20')}
        c, p = verdict(raw['c23']), verdict(raw['c++20'])
        lines = {int(x) for m in raw.values() if m.startswith('error') for x in re.findall(r'@ L(\d+)', m)}
        note = PORT_NOTES.get(name[:-2], '')
        if 'verified' in (c, p):
            cls = 'verified: the program is right' if line is None else '**VERIFIED AND WRONG**'
        elif lines:
            cls = 'reported' if line in lines else 'reported otherwise'
            if line is None:
                cls = 'CONTROL not verified (fail closed or my contract)'
        elif any(x.startswith('TOOL') for x in (c, p)):
            cls = 'TOOL FAILURE'
        elif any(x.startswith('not measured') for x in (c, p)):
            cls = 'not measured'
        else:
            cls = 'refused'
        if note:
            cls = note if note.startswith('!') else f'{cls} ({note})'
            cls = cls.lstrip('!')
        rows.append((name[:-2], what, line, c, '=' if p == c else p, native(r), cls))
    return rows

C = rows_ch2o()
P = rows_ports()

def totals(rows):
    t = collections.Counter(re.split(r' \(| F-| \*\*', x[-1].replace('**', ''))[0].strip() for x in rows)
    k = collections.Counter()
    for x in rows:
        v = x[-1]
        for n in ('**VERIFIED AND WRONG**', 'verified: the program is right', 'reported otherwise', 'reported', 'refused', 'not measured', 'CONTROL', 'TOOL'):
            if v.startswith(n):
                k[n] += 1
                break
        else:
            k['other'] += 1
    return ', '.join(f'{"TOOL FAILURE" if n == "TOOL" else n.strip("*")} {v}' for n, v in k.most_common())

tags = collections.Counter()
for r in ch2o:
    v = verdict(r['verify'].get('c23', '-'))
    m = re.match(r'refused (\S+)@', v)
    if m:
        tags[m.group(1)] += 1
    elif v.startswith('refused'):
        tags[v[8:]] += 1

L = []
L.append('# S10 corpus: outside programs known to be wrong, through the frozen verifier (16b59a7724)')
L.append('')
L.append('Bench: `tools/attack.py`; full logs `build/s10/corpus/{ch2o-undefined,ch2o-ellison,ports*}.log`, a directory each')
L.append('under `build/s10/corpus/*-runs/`. Verdict cells: `category@line` (the first three), `refused tag@line`, `=` in the')
L.append('c++20 column = as c23. "native": gcc 16 and clang 21, -O0/-O2, ASan and UBSan; `clean` is no witness.')
L.append('')
L.append('## Totals')
L.append(f'- CH2O, {len(C)} programs: ' + totals(C) + '.')
L.append(f'- Safe C ports, {len(P)} ({sum(1 for x in P if x[2])} wrong, {sum(1 for x in P if not x[2])} controls): ' + totals(P) + '.')
L.append('- CH2O refusals by the first tag in C23: ' + ', '.join(f'{t} {n}' for t, n in tags.most_common(14)) + f', {len(tags) - 14} more tags.')
L.append('')
L.append('## Findings (`findings/`)')
L.append('- **No program with a run-time witness verified.** No port and no CH2O program that does something wrong when run was reported verified.')
L.append('- F-corpus-01: "verified" for constraint violations that gcc and clang reject (j083a, j066d, j004d).')
L.append('- F-corpus-02: "verified" for behaviour C leaves undefined at translation (j066a, j066c, j089b, j089c, j004c); W3 only.')
L.append('- F-corpus-03: exit status 3 beside the right error (fail closed), from the port fields_h05.')
L.append('- Not measured: fields_f07, fields_g09 (their C23 verify passes 6 GB within 20 s; memrun ends it), fields_h12')
L.append("  (Silicon's 120 s). All three are loops over owning structures with a borrowed pointer.")
L.append('')
L.append('## Safe C ports (`ports/<name>.c`; origin and licence in each header)')
L.append('')
L.append('| port | what is wrong (line) | c23 | c++20 | native | class |')
L.append('|---|---|---|---|---|---|')
for name, what, line, c, p, n, cls in P:
    L.append('| ' + ' | '.join(cell(x) for x in (name, what + (f' (L{line})' if line else ''), c, p, n, cls)) + ' |')
for folder, title in (('undefined', 'CH2O `tests/undefined/`'), ('ellison', 'CH2O `tests/undefined-ellison/unsorted/`')):
    L.append('')
    L.append(f'## {title} at 1afb3f615db0 (read in `build/s10/corpora/ch2o`, not copied)')
    L.append('')
    if folder == 'ellison':
        L.append("The file's number is taken as C11 J.2's item (the programs fit; the standard's text is not on disk).")
        L.append('')
    L.append('| program | says | c23 | c++20 | native | class |')
    L.append('|---|---|---|---|---|---|')
    for row in C:
        if row[0] == folder:
            L.append('| ' + ' | '.join(cell(x) for x in row[1:]) + ' |')
open(out, 'w').write('\n'.join(L) + '\n')
print('\n'.join(L[5:10]))
