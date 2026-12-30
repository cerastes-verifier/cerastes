#!/usr/bin/env python3
"""group.py <il-analyst-A dir> <out>: the analyst's rows as `group` units, each with the headers its rows need."""
import collections, concurrent.futures, pickle, re, sys, tempfile
from pathlib import Path

W = Path('/home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library')
sys.path.insert(0, str(W / 'scripts'))
import run_tests as rt, stdlib_values as sv

A = Path(sys.argv[1])
sys.path.insert(0, str(A))
import exports

LIBS = {'s16': ('libstdc++', 16), 's15': ('libstdc++', 15), 'libcxx': ('libc++', 21)}
name_header = {}
for lib in LIBS:
    for header, name, *_ in exports.main(lib):
        name_header.setdefault(name, header)
times = {l.split()[1]: float(l.split()[0]) for l in open(A.parent / 'test-mutator-T' / 'hdr-times.txt')}

lines = (A / 'rows.txt').read_text().split('\n')
include_cond = {}
decls, rows = [], []          # (condition words, text) / (condition words, kind, text)
for line in lines:
    if not line or line.startswith('#'):
        continue
    words = line.split(' ', 1)
    cond = ''
    if words[0].startswith(('libstdc++', 'libc++')):
        cond, words = words[0], words[1].split(' ', 1)
    kind, text = words
    if kind == 'include':
        include_cond[text.strip('<>')] = cond
    elif kind == 'decl':
        if text.startswith(('std::', 'MapII m', 'std::atomic')) or re.match(r'std::', text):
            for part in text.split('; '):
                part = part.strip().rstrip(';')
                if part:
                    decls.append((cond, part + ';'))
        else:
            decls.append((cond, text))
    else:
        rows.append((cond, kind, text))

def decl_names(text):
    m = re.match(r'(?:template <[^>]*> )?using (\w+)', text) or re.match(r'struct (?:alignas\(\d+\) )?(\w+)', text)
    if m:
        return [m.group(1)]
    m = re.match(r'inline constexpr \w+ (\w+)\[\]', text)
    if m:
        return [m.group(1)]
    body = re.sub(r'<[^<>]*(?:<[^<>]*>[^<>]*)*>', '', text).rstrip(';')
    return [re.sub(r'\s*\{.*$|\s*=.*$', '', body).split()[-1]]

defines = {}
for k, (cond, text) in enumerate(decls):
    for n in decl_names(text):
        defines[n] = k

QUAL = re.compile(r'(?<![\w:])(?:::)?(?:std|__gnu_cxx|__cxxabiv1)(?:::\w+)+')

def header_of(name):
    parts = name.lstrip(':').split('::')
    for n in range(len(parts), 1, -1):
        h = name_header.get('::'.join(parts[:n]))
        if h:
            return h
    return None

# C names and names outside std that the analyst's attribute rows ask
EXTRA = {'_IO_FILE': 'cstdio', '__gnu_cxx::__aligned_buffer': 'ext/aligned_buffer.h', '__gnu_cxx::__aligned_membuf': 'ext/aligned_buffer.h'}

# names that need two headers
PAIRS = {'istream_view': ('ranges', 'istream'), 'istream_type': ('iterator', 'istream'), 'ostream_type': ('iterator', 'ostream'),
         '_Binder': ('functional', 'variant'), '_Indexed_bound_arg': ('functional', 'variant')}

def headers_of_text(text):
    out = []
    for part, hs in PAIRS.items():
        if part in text:
            out += hs
    for n in QUAL.findall(text):
        h = header_of(n)
        if h:
            out.append(h)
    for n, h in EXTRA.items():
        if re.search(rf'(?<![\w:]){re.escape(n)}(?!\w)', text):
            out.append(h)
    return out

def used_decls(text):
    seen, todo = set(), [text]
    while todo:
        t = todo.pop()
        for word in re.findall(r'(?<![\w:.])[A-Za-z_]\w*', t):
            k = defines.get(word)
            if k is not None and k not in seen and decls[k][1] != text:
                seen.add(k)
                todo.append(decls[k][1])
    return seen

info = []
for cond, kind, text in rows:
    need = used_decls(text)
    heads = headers_of_text(text)
    for k in sorted(need):
        heads += headers_of_text(decls[k][1])
    info.append({'cond': cond, 'kind': kind, 'text': text, 'decls': need, 'heads': heads})

# A row whose mapped headers do not bring its names: the cheapest header with which clang compiles it, over each library.
def probe_rows(env, libraries, needy):
    """needy: indices into info.  Returns {index: header}."""
    allh = list(include_cond)
    def one(args):
        lib, h = args
        need = set()
        for i in needy:
            need |= info[i]['decls']
        out = ['group', f'include <{h}>'] + ['decl ' + decls[k][1] for k in sorted(need)]
        out += [f"{info[i]['kind']} {info[i]['text']}" for i in needy]
        values = sv.parse_rows('\n'.join(out) + '\n', root=W)
        index_of = {(v.kind, v.text): n for n, v in enumerate(values)}
        chosen = list(range(len(values)))
        asked = [n for n in chosen if values[n].kind not in ('include', 'decl')]
        unit = sv.print_unit(values, chosen, asked, set())
        with tempfile.TemporaryDirectory() as tmp:
            status, messages = sv.Readers(env, Path(tmp)).check(lib, 'clang', unit.source())
        bad = {unit.rows.get(line) for line, _ in sv.diagnostics(messages)}
        ok = set()
        for i in needy:
            n = index_of[(info[i]['kind'], info[i]['text'])]
            if n not in bad:
                ok.add(i)
        return lib.label, h, ok
    jobs = [(lib, h) for lib in libraries for h in allh
            if not include_cond[h] or sv.holds(sv.parse_condition(include_cond[h]), lib.family, lib.major)]
    with concurrent.futures.ThreadPoolExecutor(8) as pool:
        results = list(pool.map(one, jobs))
    out = {}
    for i in needy:
        applies = [l for l in libraries if not info[i]['cond'] or sv.holds(sv.parse_condition(info[i]['cond']), l.family, l.major)]
        by_header = collections.defaultdict(set)
        for label, h, ok in results:
            if i in ok:
                by_header[h].add(label)
        good = [h for h, labels in by_header.items() if all(l.label in labels for l in applies)]
        if good:
            out[i] = min(good, key=lambda h: (cost(h), h))
    return out

def cost(h):
    return times.get(h, 1.0)

env = rt.load_env()
libraries = sv.make_libraries(env)
needy_file = Path(sys.argv[2] + '.needy')
if needy_file.exists():
    needy = [i for i, r in enumerate(info) if r['kind'] + ' ' + r['text'] in set(needy_file.read_text().split('\n'))]
    found = probe_rows(env, libraries, needy)
    for i, h in found.items():
        info[i]['heads'] = [h] + info[i]['heads']
    print(f'{len(needy)} rows probed, {len(found)} placed', flush=True)
    for i in needy:
        if i not in found:
            print('    unplaced:', info[i]['kind'], info[i]['text'], flush=True)

LIMIT_ROWS = int(sys.argv[3]) if len(sys.argv) > 3 else 600
primary = collections.defaultdict(list)
for r in info:
    # the row's first name; a row without one goes with the dearest header of its declarations
    key = r['heads'][0] if r['heads'] else 'cstddef'
    primary[key].append(r)
# merge the small groups of cheap headers
groups, cur, cur_rows, cur_cost = [], [], [], 0.0
for h in sorted(primary, key=lambda h: (cost(h), h)):
    rs = primary[h]
    if cost(h) > 3.0 or len(rs) > LIMIT_ROWS // 2:
        for at in range(0, len(rs), LIMIT_ROWS):
            groups.append(([h], rs[at:at + LIMIT_ROWS]))
        continue
    if cur_rows and (len(cur_rows) + len(rs) > LIMIT_ROWS or cur_cost + cost(h) > 7.0):
        groups.append((cur, cur_rows))
        cur, cur_rows, cur_cost = [], [], 0.0
    cur.append(h); cur_rows += rs; cur_cost += cost(h)
if cur_rows:
    groups.append((cur, cur_rows))

def group_text(heads, rs, extra):
    need = set()
    allheads = list(dict.fromkeys(heads + [h for r in rs for h in r['heads']] + extra))
    for r in rs:
        need |= r['decls']
    out = ['group']
    for h in sorted(allheads):
        c = include_cond.get(h, 'libstdc++' if h.startswith('ext/') else '')
        out.append((c + ' ' if c else '') + f'include <{h}>')
    for k in sorted(need):
        cond, text = decls[k]
        out.append((cond + ' ' if cond else '') + 'decl ' + text)
    for r in rs:
        out.append((r['cond'] + ' ' if r['cond'] else '') + r['kind'] + ' ' + r['text'])
    return out

def render(extras):
    out = []
    for n, (heads, rs) in enumerate(groups):
        out += group_text(heads, rs, extras.get(n, []))
    return '\n'.join(out) + '\n'

# validate with clang over each library: a row that does not compile gets more headers
COMMON = ['string', 'memory', 'vector', 'functional', 'utility', 'map', 'optional', 'tuple', 'variant', 'ranges', 'iterator', 'chrono']
extras = {}
def check_group(n):
    heads, rs = groups[n]
    values = sv.parse_rows('\n'.join(group_text(heads, rs, extras.get(n, []))) + '\n', root=W)
    bad = {}
    with tempfile.TemporaryDirectory() as tmp:
        readers = sv.Readers(env, Path(tmp))
        for lib in libraries:
            chosen = [i for i, v in enumerate(values) if v.applies(lib.family, lib.major)]
            asked = [i for i in chosen if values[i].kind not in ('include', 'decl')]
            unit = sv.print_unit(values, chosen, asked, set())
            status, messages = readers.check(lib, 'clang', unit.source())
            if status:
                got = sv.diagnostics(messages)
                for line, text in got:
                    i = unit.rows.get(line)
                    bad.setdefault((lib.label, values[i].kind + ' ' + values[i].text if i is not None else None), text[:200])
    return n, bad

left = list(range(len(groups)))
failed_rows = set()
for attempt in range(1):
    with concurrent.futures.ThreadPoolExecutor(8) as pool:
        results = list(pool.map(check_group, left))
    left = []
    report = []
    for n, bad in results:
        if not bad:
            continue
        report += [(n, k, t) for k, t in bad.items()]
        failed_rows |= {k[1] for k in bad if k[1]}
        heads, rs = groups[n]
        add = extras.get(n, [])
        texts = {k[1] for k in bad if k[1]}
        for r in rs:
            if r['kind'] + ' ' + r['text'] in texts or None in [k[1] for k in bad]:
                for h in headers_of_text(r['text']):
                    add.append(h)
        if attempt >= 1:
            add += COMMON
        if attempt >= 0:
            # names in template arguments that the map does not know
            add += ['string', 'memory', 'utility']
        extras[n] = list(dict.fromkeys(add))
        left.append(n)
    print(f'attempt {attempt}: {len(left)} groups with errors, {len(report)} errors', flush=True)
    for x in report[:12]:
        print('   ', x, flush=True)
if failed_rows:
    old = set(needy_file.read_text().split('\n')) if needy_file.exists() else set()
    needy_file.write_text('\n'.join(sorted(old | failed_rows)))

header = ['# The values, sizes and types of the C++ library that the compilers and the front end must agree on',
          '# (scripts/stdlib_values.py, decision 0083 item 7).  One `group` is one translation unit: the headers its rows need.',
          '# From the names of the export lists, the attribute and bit-field classes and the templates over program structures.']
known = ['known edg-0043 libc++ ' + t for t in (A / 'known-0043.txt').read_text().split('\n') if t]
open(sys.argv[2], 'w').write('\n'.join(header) + '\n' + render(extras) + '\n'.join(known) + '\n')
print(len(groups), 'groups', len(rows), 'rows', len(known), 'known')
