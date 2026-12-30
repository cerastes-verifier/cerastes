import sys, pickle, collections, time
import trial
lib = sys.argv[1]
rows = [l.rstrip('\n').split('\t') for l in open(f'cands-{lib}.tsv')]
# phase 1: everything but members of template specializations
p1 = [r for r in rows if r[2] not in ('malias', 'mvalue')]
lines = [trial.line_of(r[2], r[3], n) for n, r in enumerate(p1)]
t = time.time()
ok = trial.trial(lines, 'clang-' + lib, 'p1')
print(lib, 'phase1', len(lines), 'ok', len(ok), round(time.time() - t))
pickle.dump([p1[i] for i in sorted(ok)], open(f'ok1-{lib}.pkl', 'wb'))
