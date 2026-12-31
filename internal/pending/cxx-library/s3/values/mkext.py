import pickle, collections
exec(open('mkrows.py').read().split("rows = collections.defaultdict(set)")[0])
got = collections.OrderedDict()
only = []
for lib in LIBS:
    rows, oc = pickle.load(open(f'extrows-{lib}.pkl', 'rb'))
    for e in rows:
        got.setdefault(e, set()).add(lib)
    only += [f'# only clang++-21 compiles over {lib}: sizeof {e}' for e in oc]
incs = collections.OrderedDict()
for lib in LIBS:
    for l in open(f'ext-{"libcxx" if lib == "libcxx" else "s16"}.cpp'):
        incs.setdefault(l.split()[1], set()).add(lib)
out = ['include ' + h if len(v) == 3 else cond(v) + ' include ' + h for h, v in incs.items()]
for e in sorted(got):
    for kind in ('sizeof', 'alignof'):
        out.append(line(cond(got[e]), kind, e))
open('rows-ext.txt', 'w').write('\n'.join(out) + '\n')
print(len(out), len(got))
