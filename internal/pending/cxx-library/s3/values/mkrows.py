import pickle, re, os, collections
import exports
LIBS = ('s16', 's15', 'libcxx')

def cond(libs):
    s = frozenset(libs)
    return {frozenset(LIBS): '', frozenset(['s16', 's15']): 'libstdc++', frozenset(['s16']): 'libstdc++>=16',
            frozenset(['s15']): 'libstdc++<16', frozenset(['libcxx']): 'libc++',
            frozenset(['s16', 'libcxx']): 'libstdc++>=16,libc++', frozenset(['s15', 'libcxx']): 'libstdc++<16,libc++'}[s]

def line(c, kind, text):
    return (c + ' ' if c else '') + kind + ' ' + text

INT = {'bool', 'char', 'signed char', 'unsigned char', 'wchar_t', 'char8_t', 'char16_t', 'char32_t', 'short',
       'unsigned short', 'int', 'unsigned int', 'long', 'unsigned long', 'long long', 'unsigned long long', '__int128',
       'unsigned __int128', 'float', 'double', 'long double'}
ORDER = {'sizeof': 0, 'alignof': 1, 'signed': 2, 'same': 3, 'value': 4}
rows = collections.defaultdict(set)       # (header, name, expr, kind, text) -> libs
for lib in LIBS:
    keep, types = pickle.load(open(f'ok3-{lib}.pkl', 'rb'))
    for name, header, form, expr in keep:
        if 'aligned_storage<1, 1000>' in expr:
            continue
        def add(kind, text):
            rows[(header, name, expr, kind, text)].add(lib)
        if form in ('value', 'mvalue', 'tmplv'):
            add('value', expr)
            continue
        add('sizeof', expr)
        add('alignof', expr)
        t = types.get(expr)
        if t == 'enum':
            add('signed', f'std::underlying_type_t<{expr}>')
        elif t is not None and t != 'class' and t != '?' and 'class' not in t:
            add('same', f'{expr} , {t}')
            if t in INT:
                add('signed', expr)

# one text listed under more than one header or name: the first only
merged = {}
for (header, name, expr, kind, text), libs in rows.items():
    k = (kind, text)
    if k not in merged:
        merged[k] = [(header, name, expr), set()]
    merged[k][1] |= libs
    merged[k][0] = min(merged[k][0], (header, name, expr))
new = sorted(((hne[0], hne[1], hne[2], ORDER[kind], kind, text, libs) for (kind, text), (hne, libs) in merged.items()))

# session 1's rows
src = open('s1/values.cpp').read()
s1 = collections.OrderedDict()
for lib in LIBS:
    for l in open(f'trial/s1-{lib}.out').read().splitlines():
        kind, rest = l.split(' ', 1)
        expr = rest.rsplit(' = ', 1)[0]
        if kind == 'noexcept':
            kind, expr = 'value', f'noexcept({expr})'
        if kind == 'same':
            a, b = expr.rsplit(' , ', 1)
            expr = f'{a} , {b}'
        s1.setdefault((kind, expr), set()).add(lib)
lines = src.splitlines()
incs = [l.split('<')[1].split('>')[0] for l in lines if l.startswith('#include <')]
a = next(i for i, l in enumerate(lines) if l.startswith('template <typename... T> using Tup'))
b = next(i for i, l in enumerate(lines) if l.startswith('#define VC'))
decls = [l for l in lines[a:b]]
loc = [i for i, l in enumerate(lines) if l.strip().startswith('std::string s; std::string_view sv;')][0]
decls += [l.strip().replace(" (void)i;", "") for l in lines[loc:loc + 3]]

headers = {'libcxx': set(), 's16': set(), 's15': set()}
exported = {lib: {h for h, _, _ in exports.main(lib)} for lib in LIBS}
dirs = {'s16': '/usr/include/c++/16', 's15': '/usr/include/c++/15', 'libcxx': '/usr/lib/llvm-21/include/c++/v1'}
allh = sorted(set().union(*exported.values()) | set(incs))
out = ['# rows of the library values comparison (cerastes, C++ library row session 3): [<condition> ]<kind> <text>']
for h in allh:
    if h == 'bits/stdc++.h':
        continue
    have = [l for l in LIBS if os.path.exists(f'{dirs[l]}/{h}') or os.path.exists(f'{dirs[l]}/backward/{h}')]
    if have:
        out.append(line(cond(have), 'include', f'<{h}>'))
for d in decls:
    out.append('decl ' + d)
out.append('# session 1: the 948 rows of internal/pending/cxx-library/s1/step0/values (noexcept E as value noexcept(E))')
out += [line(cond(libs), kind, text) for (kind, text), libs in s1.items()]
extra = []
pdecls = pickle.load(open('pdecls.pkl', 'rb'))
for title, pat in (('library classes whose definition has alignas, an aligned, packed or mode attribute, [[no_unique_address]] or a bit-field (attrscan.py)', 'attrrows'),
                   ('each class template over a program structure of alignment 1, 4, 8 and 16', 'prows')):
    got = collections.OrderedDict()
    only = []
    for lib in LIBS:
        d = pickle.load(open(f'{pat}-{lib}.pkl', 'rb'))
        exprs = d[0] if pat == 'attrrows' else [r[2] for r in d[0]]
        for e in exprs:
            if 'aligned_storage<1, 1000>' not in e:
                got.setdefault(e, set()).add(lib)
        only += [f'# only clang++-21 compiles over {lib}: sizeof {e if isinstance(e, str) else e[2]}' for e in d[1]]
    extra.append((title, pat, got, only))
out.append('# every name of the export lists: sorted by header, then name')
seen = set(s1)
for header, name, expr, _, kind, text, libs in new:
    if (kind, text) not in seen:
        out.append(line(cond(libs), kind, text))
for header, name, expr, _, kind, text, libs in new:
    seen.add((kind, text))
for title, pat, got, only in extra:
    out.append('# ' + title)
    if pat == 'prows':
        out += ['decl ' + d for d in pdecls]
    for e in sorted(got):
        for kind in ('sizeof', 'alignof'):
            if (kind, e) not in seen:
                seen.add((kind, e))
                out.append(line(cond(got[e]), kind, e))
    out += only
open('rows.txt', 'w').write('\n'.join(out) + '\n')
print(len(s1), len(new), len(out))
print(collections.Counter(l.split()[1] if l.split()[0].startswith('lib') else l.split()[0] for l in out if not l.startswith('#')))
