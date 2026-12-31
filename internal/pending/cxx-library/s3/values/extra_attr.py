"""rows of the flagged records: every record of attr-<lib>.tsv, with argument lists at any one component."""
import pickle, collections, re, os
import trial, cands
EXT = {'s16': ['ext/random', 'ext/rope', 'experimental/simd', 'experimental/buffer', 'experimental/executor',
               'experimental/memory_resource', 'experimental/scope', 'experimental/socket', 'ext/aligned_buffer.h',
               'ext/pb_ds/assoc_container.hpp', 'ext/pb_ds/priority_queue.hpp', 'tr1/memory', 'tr1/type_traits']}
EXT['s15'] = EXT['s16']
EXTRA_LISTS = ["int, int, int", "int, char, int", "16", "16, 8", "int, int, std::less<int>", "float", "int, true",
               "int, false", "char, 1", "int, std::allocator<int>, __gnu_cxx::_S_atomic", "int, std::default_delete<int>",
               "int, int, std::less<int>, std::allocator<int>", "int, __gnu_cxx::_S_atomic", "int, std::experimental::simd_abi::native<int>",
  "std::ranges::ref_view<std::vector<int>>, bool(*)(int)", "std::ranges::ref_view<std::vector<int>>, int(*)(int)", "std::ranges::owning_view<std::vector<std::string>>",
  "std::string_view, std::string_view", "std::ranges::ref_view<std::vector<std::pair<int, int>>>, 0", "std::ranges::ref_view<std::vector<int>>, std::identity"]
for lib in ('s16', 's15', 'libcxx'):
    recs = [l.rstrip('\n').split('\t') for l in open(f'attr-{lib}.tsv')]
    lines, meta = [], []
    for q, t, attrs in recs:
        if '(' in q or q.startswith('type'):
            continue
        parts = q.split('::')
        exprs = [q] if not int(t) else []
        if int(t):
            for i in range(len(parts)):
                if parts[i] in ('std', '__gnu_cxx', 'ranges', '__detail', 'chrono', 'views', '__format', '__unicode'):
                    continue
                for a in cands.LISTS + EXTRA_LISTS:
                    if not a:
                        continue
                    exprs.append('::'.join(parts[:i] + [f'{parts[i]}<{a}>'] + parts[i + 1:]))
        for e in exprs:
            meta.append((q, e, attrs))
    lines = [f'static_assert(sizeof({e}) > 0);' for _, e, _ in meta]
    ok = trial.trial(lines, 'clang-' + lib, 'attr')
    keep = collections.defaultdict(list)
    for i in sorted(ok):
        q, e, attrs = meta[i]
        if len(keep[q]) < 3:
            keep[q].append(e)
    gxx = {'s16': 'gxx-16', 's15': 'gxx-15'}.get(lib)
    rows = [e for es in keep.values() for e in es]
    only_clang = []
    if gxx:
        g = trial.trial([f'static_assert(sizeof({e}) > 0);' for e in rows], gxx, 'attrg')
        only_clang = [e for i, e in enumerate(rows) if i not in g]
        rows = [e for i, e in enumerate(rows) if i in g]
    none = [q for q, _, _ in recs if q not in keep]
    pickle.dump((rows, only_clang, none, {e: q for q, es in keep.items() for e in es}), open(f'attrrows-{lib}.pkl', 'wb'))
    print(lib, 'flagged', len(recs), 'with rows', len(keep), 'rows', len(rows), 'only clang', only_clang, 'no row', len(none))
    print('   ', ' '.join(none))
