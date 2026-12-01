#!/usr/bin/env python3
"""variant_check.py <base scripts dir> <new scripts dir> <vpr>...
For every unit that the NEW lint judges with two or more allocation variants: the lines that the BASE lint reports and the NEW lint does not (newly clean), and whether each is clean under the
BASE lint when the unit is cut down to ONE variant (the `alloc_struct_*` methods that state a collided member key and are outside the variant are replaced by comment lines).  Per line and
per group (declaration, receiver root, the NEW lint's own grouping).  Prints one line per file and a total; details for every line or group that no single-variant base run explains."""
import importlib.util, sys, re, os

def load(d, name):
    sys.path.insert(0, d)
    spec = importlib.util.spec_from_file_location(name, os.path.join(d, 'lint_viper.py'))
    m = importlib.util.module_from_spec(spec)
    sys.modules[name] = m
    spec.loader.exec_module(m)
    sys.path.pop(0)
    return m

base = load(sys.argv[1], 'lint_base')
new = load(sys.argv[2], 'lint_new')
tot = dict(files=0, units=0, gone=0, line_unexplained=0, groups=0, group_unexplained=0, newprob=0)
verbose = os.environ.get('VC_VERBOSE') == '1'
for path in sys.argv[3:]:
    text = open(path, errors='replace').read()
    mp = path + '.map'
    map_text = open(mp, errors='replace').read() if os.path.exists(mp) else None
    tot['files'] += 1
    src = new.split_source(text)
    decls = new.declarations(src)
    variants = new._allocation_variants(src, decls)
    if len(variants) < 2:
        # one run: the new lint must equal the base lint
        pb = base.lint_vpr(text, map_text, path, mp)
        pn = new.lint_vpr(text, map_text, path, mp)
        if pb != pn:
            # item 2 (leaf_value) may add problems; report any line that is CLEAN now and was not
            sb, sn = set(pb), set(pn)
            if sb - sn:
                print(f'ONE-VARIANT unit with newly clean lines: {path}: {len(sb - sn)}')
                for x in sorted(sb - sn)[:5]:
                    print('    ' + x[:300])
        continue
    tot['units'] += 1
    pref = re.compile(re.escape(path) + r':([0-9]+): ')
    def lines_of(problems):
        out = {}
        for x in problems:
            m = pref.match(x)
            out.setdefault(int(m.group(1)) if m else 0, []).append(x)
        return out
    pb = lines_of(base.lint_vpr(text, map_text, path, mp))
    pn = lines_of(new.lint_vpr(text, map_text, path, mp))
    gone = sorted(set(pb) - set(pn))
    newp = sorted(set(pn) - set(pb))
    tot['gone'] += len(gone)
    tot['newprob'] += len(newp)
    # the allocations and the collided keys
    allocs = [d for d in decls if d.kind == 'method' and d.name.startswith(new.ALLOC_PREFIX) and new.STRUCT_ALLOC_RE.match(d.name[len(new.ALLOC_PREFIX):])]
    def tables(sel):
        new._ONLY_ALLOC = sel
        try:
            return dict(new.scalar_array_members(src, decls)), dict(new.element_array_members(src, decls)[0])
        finally:
            new._ONLY_ALLOC = None
    t_none = tables(None)
    own = {}
    for d in allocs:
        n = d.name[len(new.ALLOC_PREFIX):]
        ts = tables(frozenset({n}))
        own[n] = (set(ts[0]) - set(t_none[0])) | {('E',) + tuple(k) for k in (set(ts[1]) - set(t_none[1]))}
    src_lines = text.split('\n')
    per_variant = []
    for v in variants:
        drop = [d for d in allocs if d.name[len(new.ALLOC_PREFIX):] not in v and own[d.name[len(new.ALLOC_PREFIX):]]]
        ls = list(src_lines)
        removed = set()
        for d in drop:
            a = d.line
            # the trusted-contract comment lines right above
            while a - 2 >= 0 and ls[a - 2].lstrip().startswith('//'):
                a -= 1
            for i in range(a, (d.end_line or d.line) + 1):
                ls[i - 1] = '// removed by variant_check'
                removed.add(i)
        cut = '\n'.join(ls)
        # the cut unit must have ONE variant under the new reader (no collision left)
        s2 = new.split_source(cut)
        nv = len(new._allocation_variants(s2, new.declarations(s2)))
        pv = lines_of(base.lint_vpr(cut, map_text, path, mp))
        per_variant.append((v, nv, pv, removed))
    def group_of(line):
        dn = ''
        for d in decls:
            if d.line <= line <= (d.end_line or d.line):
                dn = d.name
                break
        return dn, (new._receiver_of_line(src.code[line - 1]) if 1 <= line <= len(src.code) else '')
    bad_lines = [l for l in gone if all(l in pv for (_v, _nv, pv, _r) in per_variant)]
    tot['line_unexplained'] += len(bad_lines)
    groups = {}
    for l in gone:
        groups.setdefault(group_of(l), []).append(l)
    # every line of the unit by group (to test that ONE cut run has no problem on ANY line of the group)
    all_by_group = {}
    for i in range(1, len(src.code) + 1):
        all_by_group.setdefault(group_of(i), []).append(i)
    bad_groups = []
    still = 0
    for g, ls_ in groups.items():
        if any(l in pn for l in all_by_group.get(g, [])):
            still += 1  # the group is still refused by the new lint (reported at other lines): not newly clean
            continue
        tot['groups'] += 1
        ok = False
        for (_v, _nv, pv, removed) in per_variant:
            # every line of the group that the BASE lint reports on the whole unit is clean under the base lint on the unit cut to this variant
            if not any(l in pv and l in pb for l in all_by_group.get(g, []) if l not in removed):
                ok = True
                break
        if not ok:
            bad_groups.append((g, ls_))
    tot['group_unexplained'] += len(bad_groups)
    nvs = [nv for (_v, nv, _pv, _r) in per_variant]
    print(f'{os.path.basename(path)}: variants {len(variants)} (cut units have {nvs} variants) base {len(pb)} new {len(pn)} gone {len(gone)} newprob {len(newp)} | lines no cut run explains {len(bad_lines)} | groups {len(groups)} ({still} still refused), no cut run explains {len(bad_groups)}')
    if verbose or bad_lines or bad_groups:
        for l in bad_lines[:6]:
            print(f'    LINE {l}: {src_lines[l - 1].strip()[:230]}')
        for (g, ls_) in bad_groups[:6]:
            print(f'    GROUP {g}: lines {ls_[:12]}')
            for (v, _nv, pv, removed) in per_variant:
                hit = [l for l in all_by_group.get(g, []) if l in pv and l in pb and l not in removed]
                print(f'        variant {sorted(v)}: cut-base problems in the group at {hit[:10]}' + (f' e.g. {pv[hit[0]][0][len(path):][:260]}' if hit else ''))
print('TOTAL', tot)
