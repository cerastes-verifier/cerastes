import pickle, collections
import trial, cands
SIMD = ['float', 'double', 'int', 'char', 'long long', 'float, std::experimental::simd_abi::fixed_size<4>',
        'int, std::experimental::simd_abi::fixed_size<8>', 'double, std::experimental::simd_abi::fixed_size<3>',
        'float, std::experimental::simd_abi::scalar', 'float, 4', 'int, 16', 'char, std::char_traits<char>', 'wchar_t']
for lib in ('s16', 's15', 'libcxx'):
    d, names = pickle.load(open(f'ext-{lib}.pkl', 'rb'))
    names = [n for n in names if '::detail::' not in n]
    meta = []
    for n in names:
        for k, i in d[n]:
            if k in ('ClassTemplateDecl', 'TypeAliasTemplateDecl'):
                for a in SIMD + [x for x in cands.LISTS if x]:
                    meta.append((n, f'{n}<{a}>'))
            elif k in ('CXXRecordDecl', 'TypeAliasDecl', 'TypedefDecl'):
                meta.append((n, n))
    allf = f'ext-{"libcxx" if lib == "libcxx" else "s16"}.cpp'
    trial.LIB['clang-e-' + lib] = (trial.LIB['clang-' + lib][0], allf)
    ok = trial.trial([f'static_assert(sizeof({e}) > 0);' for _, e in meta], 'clang-e-' + lib, 'ext-' + lib)
    keep = collections.defaultdict(list)
    for i in sorted(ok):
        n, e = meta[i]
        if len(keep[n]) < (8 if 'simd' in n else 2) and e not in keep[n]:
            keep[n].append(e)
    rows = [e for v in keep.values() for e in v]
    gxx = {'s16': 'gxx-16', 's15': 'gxx-15'}.get(lib)
    only_clang = []
    if gxx:
        trial.LIB['gxx-e-' + lib] = (trial.LIB[gxx][0], allf)
        g = trial.trial([f'static_assert(sizeof({e}) > 0);' for e in rows], 'gxx-e-' + lib, 'extg-' + lib)
        only_clang = [e for i, e in enumerate(rows) if i not in g]
        rows = [e for i, e in enumerate(rows) if i in g]
    pickle.dump((rows, only_clang), open(f'extrows-{lib}.pkl', 'wb'))
    print(lib, 'names', len(names), 'rows', len(rows), 'simd rows', sum('simd' in r for r in rows), 'only clang', len(only_clang), only_clang[:10])
