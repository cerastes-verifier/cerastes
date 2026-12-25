import sys, re, subprocess, os
# silver_wands.py <file.vpr>...: run the pinned Silicon (default options, as Silver's tests do) on Silver's own wand tests; compare the lines it reports with the file's ExpectedOutput marks
S = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1'
def expected(path):
    exp = set(); pend = []
    for i, line in enumerate(open(path), 1):
        s = line.strip()
        m = re.match(r'//::\s*(ExpectedOutput|UnexpectedOutput|MissingOutput)\(([^,)]*)(?:,\s*([^)]*))?\)', s)
        if m:
            pend.append((m.group(1), m.group(2), m.group(3) or '')); continue
        if s.startswith('//') or not s:
            continue
        if pend:
            kinds = {}
            for k, e, where in pend:
                kinds.setdefault(e, []).append((k, where))
            for e, ks in kinds.items():
                want = any(k == 'ExpectedOutput' for k, _ in ks)
                miss = any(k == 'MissingOutput' and 'silicon' in w for k, w in ks)
                unexp = any(k == 'UnexpectedOutput' and 'silicon' in w for k, w in ks)
                if (want and not miss) or unexp:
                    exp.add(i)
            pend = []
    return exp
for path in sys.argv[1:]:
    env = dict(os.environ)
    cmd = [S + '/tools/memrun', 'timeout', '-k', '5', '120', env['CERASTES_JAVA'], '-Xss128m', '-jar', env['SILICON_JAR'], '--z3Exe', env['Z3_EXE'], path]
    d = S + '/audit-k/run/silver'; os.makedirs(d, exist_ok=True)
    out = subprocess.run(cmd, capture_output=True, text=True, cwd=d).stdout
    got = set(int(m.group(1)) for m in re.finditer(r'@(\d+)\.\d+', out))
    exp = expected(path)
    name = '/'.join(path.split('/')[-2:])
    verdict = 'SAME' if got == exp else 'DIFFERENT'
    print(f'{verdict} {name}: expected lines {sorted(exp)} reported {sorted(got)}' + ('' if 'Silicon f' in out else ' [no verdict line: ' + out[-200:].replace('\n', ' ') + ']'))
