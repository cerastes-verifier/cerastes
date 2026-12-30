# runlint.py list out.json jobs [scripts dir]
import sys, json
from pathlib import Path
from concurrent.futures import ProcessPoolExecutor
root = sys.argv[4] if len(sys.argv) > 4 else '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/scripts'
sys.path.insert(0, root); sys.dont_write_bytecode = True
import lint_viper as L
def one(f):
    p = Path(f); m = Path(f + '.map')
    try: return f, L.lint_vpr(p.read_text(), m.read_text() if m.exists() else None, 'x')
    except Exception as e: return f, [f'x:0: CRASH {type(e).__name__} {e}']
if __name__ == '__main__':
    fs = [l for l in Path(sys.argv[1]).read_text().split('\n') if l]
    with ProcessPoolExecutor(int(sys.argv[3])) as ex:
        res = {}
        for f, got in ex.map(one, fs, chunksize=2):
            res[f] = got
            if got: print('FINDING', f, got[:2], flush=True)
            if len(res) % 1000 == 0: print('done', len(res), flush=True)
    json.dump(res, open(sys.argv[2], 'w'))
    bad = {k: v for k, v in res.items() if v}
    print(len(res), 'files', len(bad), 'with findings', sum(map(len, bad.values())), 'findings')
    for k, v in list(bad.items())[:6]: print(k, v[:3])
