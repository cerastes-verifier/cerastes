"""each exported class template over a program structure of alignment 1, 4, 8 and 16: size and alignment."""
import pickle, collections
import trial, exports, cands
DECLS = ['struct alignas(1) RowP1 { char c[3]; };', 'struct alignas(4) RowP4 { char c[5]; };',
         'struct alignas(8) RowP8 { char c[9]; };', 'struct alignas(16) RowP16 { char c[17]; };']
LISTS = ['{P}', 'int, {P}', '{P}, int', '{P}, char', 'char, {P}', '{P}, {P}', '{P}, 3', '{P}, 0', '{P}, std::hash<int>, std::equal_to<int>',
         'int, {P}, std::hash<int>, std::equal_to<int>', '{P}()', 'void({P})', '{P}*', 'std::vector<{P}>', '{P}, {P}, char',
         'char, {P}, int', 'std::ranges::ref_view<std::vector<{P}>>, bool(*)({P})', '{P}, std::default_delete<{P}>']
for lib in ('s16', 's15', 'libcxx'):
    d = pickle.load(open(f'decls-{lib}.pkl', 'rb'))
    names = []
    for h, n, t in exports.main(lib):
        if any(k in ('ClassTemplateDecl', 'TypeAliasTemplateDecl') for k, i, q in cands.resolve(d, n)):
            names.append((h, n))
    meta = [(h, n, P, a, f'{n}<{a.format(P=P)}>') for h, n in names for P in ('RowP1', 'RowP4', 'RowP8', 'RowP16') for a in LISTS]
    allfile = 'all-libcxx.cpp' if lib == 'libcxx' else 'all-s16.cpp'
    trial.LIB['clang-p-' + lib] = (trial.LIB['clang-' + lib][0], 'p-' + allfile)
    open('p-' + allfile, 'w').write(open(allfile).read() + '\n'.join(DECLS) + '\n')
    ok = trial.trial([f'static_assert(sizeof({m[4]}) > 0);' for m in meta], 'clang-p-' + lib, 'ps-' + lib)
    keep = collections.defaultdict(list)
    for i in sorted(ok):
        h, n, P, a, e = meta[i]
        if len(keep[(n, P)]) < 4:
            keep[(n, P)].append((h, n, e))
    rows = [r for v in keep.values() for r in v]
    only_clang = []
    gxx = {'s16': 'gxx-16', 's15': 'gxx-15'}.get(lib)
    if gxx:
        trial.LIB['gxx-p-' + lib] = (trial.LIB[gxx][0], 'p-' + allfile)
        g = trial.trial([f'static_assert(sizeof({r[2]}) > 0);' for r in rows], 'gxx-p-' + lib, 'psg-' + lib)
        only_clang = [r for i, r in enumerate(rows) if i not in g]
        rows = [r for i, r in enumerate(rows) if i in g]
    pickle.dump((rows, only_clang), open(f'prows-{lib}.pkl', 'wb'))
    print(lib, 'templates', len(names), 'with a row', len({r[1] for r in rows}), 'rows', len(rows), 'only clang', len(only_clang), [r[2] for r in only_clang][:6])
pickle.dump(DECLS, open('pdecls.pkl', 'wb'))
