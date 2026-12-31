import pickle, collections
rows = [l.rstrip('\n').split('\t') for l in open('cands-s16.tsv')]
tm = {r[0] for r in rows if r[2] in ('tmpl', 'tmplv')}
for lib in ('s16', 'libcxx'):
    keep, types = pickle.load(open(f'ok3-{lib}.pkl', 'rb'))
    have = {r[0] for r in keep}
    cl = [l.rstrip('\n').split('\t') for l in open(f'cands-{lib}.tsv')]
    tm = {r[0] for r in cl if r[2] == 'tmpl'}
    print(lib, len(tm), 'templates, uncovered', len(tm - have))
    print(' '.join(sorted(tm - have)))
