# for every must-fail walk test, the Viper row that Silicon reports on the unmutated text (which row of the record the test kills)
import concurrent.futures, json, os, pathlib, re, sys
W = pathlib.Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14')
sys.path.insert(0, str(W / 'scripts'))
import viper_mutate as vm  # noqa: E402
D = W / 'build/s14/s1/test-mutator-d'
L = D / 'lane'
env = vm.silicon_env()
classes = frozenset(vm.WALK_CLASSES)
def one(path):
    case = vm.load_case(W / path, L / 'vpr', classes)
    if isinstance(case, str) or not case.expected:
        return None
    work = L / 'tmp' / 'rows'
    work.mkdir(parents=True, exist_ok=True)
    p = work / (re.sub(r'\W', '_', path) + '.vpr')
    p.write_text('\n'.join(case.lines))
    run = vm.run_silicon(p, env, jvm_opts=None if False else vm.JVM_OPTS)
    p.unlink()
    out = []
    for e in run.errors:
        vid = vm.viper_id_of(e.message)
        hit = [r for r in case.rows if r.vpr_line == e.line and r.viper_id == vid]
        out.append({'vline': e.line, 'id': vid, 'row': case.lines[e.line - 1].strip(), 'cat': sorted({f'{h.category}@L{h.line}' for h in hit})})
    return {'test': path, 'problem': run.problem, 'errors': out}
tests = (L / 'list.txt').read_text().split()
with concurrent.futures.ThreadPoolExecutor(4) as pool:
    res = [r for r in pool.map(one, tests) if r]
(L / 'failing-rows.jsonl').write_text(''.join(json.dumps(r) + '\n' for r in res))
print(len(res), 'must-fail cases')
