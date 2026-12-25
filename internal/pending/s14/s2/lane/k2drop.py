# the K2 mutants the walk classes do not have (coordinator's point d): the step's `else` package dropped, `w_g := w_n` dropped, the give-back's condition
# row dropped; and which tests report through each of the two marked rows of the step's script `fold`.  Over the lane's K2 cases (tests named pred_walk_*).
# k2drop.py [--count-only]: results in k2drop.jsonl and k2drop.txt
import concurrent.futures, json, pathlib, re, sys, collections
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
sys.path.insert(0, str(W / 'scripts'))
import viper_mutate as vm  # noqa: E402
import lint_mutate as lm  # noqa: E402
L = pathlib.Path(__file__).resolve().parent


def mutants(case):
    lines = case.lines
    code = [vm.code_of(x) for x in lines]
    shapes = vm.walk_shapes(lines)
    out = []
    for number, a, b in shapes.steps:
        for i in range(a, b + 1):
            if code[i].strip() != '} else {':
                continue
            depth, j = 1, i + 1
            while j < len(code):
                depth += code[j].count('{') - code[j].count('}')
                if depth <= 0:
                    break
                j += 1
            if any(code[k].strip().startswith('package ') for k in range(i + 1, j)):
                out.append(lm.Mutant('k2-else-dropped', i + 1, f'walk {number}: the `else` package dropped', drops=set(range(i + 2, j + 1))))
    i = 0
    while i < len(code):
        if m := vm.GHOST_UPDATE_RE.match(code[i]):
            j = i
            while j + 1 < len(code) and vm.GHOST_UPDATE_RE.match(code[j + 1]):
                j += 1
            out.append(lm.Mutant('k2-ghost-update-dropped', i + 1, f'walk {m.group(2)}: the `w_g := w_n` of one update site dropped ({j - i + 1})', drops=set(range(i + 1, j + 2))))
            i = j
        i += 1
    for number, a, b in shapes.givebacks:
        rows = [i for i in range(a + 1, b) if code[i].strip().startswith('assert ') and not re.match(rf'^\s*assert \(w_c_{number} != null\) ==> \(perm\(lvloc', code[i])]
        if rows:
            out.append(lm.Mutant('k2-when-row-dropped', rows[0] + 1, f'walk {number}: the give-back\'s condition row(s) dropped ({len(rows)})', drops={i + 1 for i in rows}))
    return out


def marked(case, run):
    code = [vm.code_of(x).strip() for x in case.lines]
    return sorted({f'fold.failed[{e.reason}]' for e in run.errors if code[e.line - 1].startswith('fold acc(P_') and vm.viper_id_of(e.message) == 'fold.failed'
                   and any(r.vpr_line == e.line and r.reason for r in case.rows)})


def main():
    tests = [t for t in (L / 'list.txt').read_text().split() if pathlib.Path(t).name.startswith('pred_walk_')]
    cases = []
    for t in tests:
        case = vm.load_case(W / t, L / 'vpr', frozenset(vm.WALK_CLASSES))
        if isinstance(case, str):
            print(f'skipped {t}: {case}')
            continue
        cases.append(case)
    work = [(c, m) for c in cases for m in mutants(c)]
    print(len(cases), 'cases,', dict(collections.Counter(m.cls for _c, m in work)))
    if '--count-only' in sys.argv:
        return
    env = vm.silicon_env()
    tmp = L / 'tmp' / 'k2drop'
    tmp.mkdir(parents=True, exist_ok=True)

    def base(case):
        p = tmp / ('base_' + re.sub(r'\W', '_', case.test) + '.vpr')
        p.write_text('\n'.join(case.lines))
        run = vm.run_silicon(p, env, jvm_opts=vm.JVM_OPTS)
        p.unlink()
        got, problems = vm.map_errors(run.errors, case.rows)
        ok = got == case.expected and not problems and (bool(case.expected) or run.verified)
        return case.test, ok, marked(case, run), problems

    def one(item):
        case, mut = item
        text, _map = vm.apply_mutant(case.lines, case.map_text, mut)
        p = tmp / (re.sub(r'\W', '_', case.test) + f'_{mut.cls}_{mut.line}.vpr')
        p.write_text(text)
        run = vm.run_silicon(p, env, jvm_opts=vm.JVM_OPTS)
        p.unlink()
        kind, detail = vm.judge(case.expected, run, case.rows)
        return {'test': case.test, 'cls': mut.cls, 'line': mut.line, 'desc': mut.desc, 'kind': kind, 'detail': detail}

    with concurrent.futures.ThreadPoolExecutor(6) as pool:
        bases = list(pool.map(base, cases))
        res = list(pool.map(one, work))
    (L / 'k2drop.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in res))
    out = []
    bad = [b for b in bases if not b[1]]
    out += [f'BASE NOT AS EXPECTED: {t} {p}' for t, _ok, _m, p in bad]
    good = {b[0] for b in bases if b[1]}
    for reason in ('fold.failed[assertion.false]', 'fold.failed[insufficient.permission]'):
        out.append(f'marked row {reason}: ' + (', '.join(t for t, ok, m, _p in bases if reason in m) or 'NO TEST'))
    for cls in ('k2-else-dropped', 'k2-ghost-update-dropped', 'k2-when-row-dropped'):
        rs = [r for r in res if r['cls'] == cls and r['test'] in good]
        killed = [r for r in rs if r['kind'] not in ('same', 'invalid')]
        out.append(f'== {cls}: {len(rs)} mutants, {len(killed)} killed, {sum(r["kind"] == "same" for r in rs)} survivors, {sum(r["kind"] == "invalid" for r in rs)} invalid')
        out.append('  killed by: ' + ', '.join(sorted({r['test'].split('tests/memory/')[1] for r in killed})))
        out += [f"  {r['kind']}: {r['test'].split('tests/memory/')[1]} V{r['line']} {r['desc']} {r['detail'][:80]}" for r in rs if r['kind'] in ('same', 'invalid')]
    (L / 'k2drop.txt').write_text('\n'.join(out) + '\n')
    print('\n'.join(out))


if __name__ == '__main__':
    main()
