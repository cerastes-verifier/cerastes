#!/usr/bin/env python3
"""ta.py: record 0084 C3, template arguments: every type that a verified function or a file-scope entity of a verified
file names whose instance has a constant as a template argument, or an array bound inside a type argument (nested
instances included).  Same driver as tv2.py (--list --out --jobs --fe); one TA line a type and file line."""
import collections, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ildisp, tv2


def args_of(cx, t):
    """[(kind, addr)] of the template arguments of the instance that the type record t names."""
    out = [(p.rsplit('.', 1)[1], a) for p, a in t.refs if p.startswith('template_arg_list.')]
    ex = cx.ref(t, 'extra_info')
    s = cx.recs.get(ex) if ex else None
    if s is not None:
        out += [(p.rsplit('.', 1)[1], a) for p, a in s.refs if p.startswith('template_arg_list.')]
    return out


def has_bound(cx, addr, seen):
    """An array type with a count or a bound inside the type at addr."""
    if addr in seen:
        return False
    seen.add(addr)
    r = cx.recs.get(addr)
    if r is None:
        return False
    k = r.a.get('ck')
    if k == 'tk_array':
        if cx.ref(r, 'bound_constant') or (tv2.num(r.a.get('number_of_elements')) or 0) > 0:
            return True
        return has_bound(cx, cx.ref(r, 'element_type'), seen)
    for path in ('typeref_type', 'type_pointed_to', 'return_type'):
        u = cx.ref(r, path)
        if u and has_bound(cx, u, seen):
            return True
    if k == 'tk_routine':
        ex = cx.ref(r, 'extra_info')
        s = cx.recs.get(ex) if ex else None
        pt = cx.ref(s, 'param_type_list') if s else cx.ref(r, 'param_type_list')
        while pt and pt in cx.recs:
            u = cx.ref(cx.recs[pt], 'type')
            if u and has_bound(cx, u, seen):
                return True
            pt = cx.ref(cx.recs[pt], 'next')
    return False


def bad(cx, addr, memo, depth=0):
    """None, or why the type at addr names an instance with a constant argument or a bound inside a type argument."""
    if addr in memo:
        return memo[addr]
    memo[addr] = None
    t = cx.recs.get(addr)
    res = None
    if t is not None and t.kind == 'type' and t.a.get('is_nonreal_class') != 'TRUE' and depth < 30:
        for kind, a in args_of(cx, t):
            u = cx.recs.get(a)
            if u is None:
                continue
            if kind == 'constant':
                if u.a.get('ck') != 'ck_template_param':
                    res = 'constant argument %s' % u.a.get('integer_value', u.a.get('ck'))
            elif kind == 'type':
                if has_bound(cx, a, set()):
                    res = 'array bound in a type argument'
                else:
                    inner = bad_in(cx, a, memo, depth + 1)
                    if inner:
                        res = 'inside a type argument: ' + inner
            if res:
                break
    memo[addr] = res
    return res


def bad_in(cx, addr, memo, depth):
    """bad() for the types that the type at addr names (through typedefs, pointers, references and arrays)."""
    seen = set()
    while addr and addr not in seen:
        seen.add(addr)
        r = cx.recs.get(addr)
        if r is None:
            return None
        why = bad(cx, addr, memo, depth)
        if why:
            return why
        addr = cx.ref(r, 'typeref_type') or cx.ref(r, 'type_pointed_to') or cx.ref(r, 'element_type')
    return None


def position(cx, a):
    r = cx.recs.get(a)
    if r is None:
        return None
    for key in ('source_corresp.decl_position.seq', 'position.seq', 'expr_range.start.seq'):
        s = r.a.get(key)
        if s and s != '0':
            f, line = cx.unit.where(int(s))
            if f in cx.unit.own_files:
                return (os.path.basename(cx.unit.filenames.get(f, '?')), line, f)
    return None


def where_named(cx, t, refby):
    """(file, line) of the nearest user position that reaches the type, breadth first up the referrers."""
    q = collections.deque([(t, 0)])
    seen = {t}
    while q:
        a, d = q.popleft()
        r = cx.recs.get(a)
        # an instance's own position is its template's declaration, not where it is named
        p = None if (r is not None and (r.kind == 'template' or r.kind == 'type' and args_of(cx, r))) else position(cx, a)
        if p:
            return p
        if d > 12:
            continue
        for r2, _ in refby.get(a, []):
            if r2 not in seen:
                seen.add(r2)
                q.append((r2, d + 1))
    return None


def analyze(path, mode, recs, extra=''):
    cx = tv2.Ctx(recs)
    unit = cx.unit
    own_regions = set()
    for r in recs.values():
        if r.kind == 'scope' and r.a.get('ck') == 'sck_function':
            for p, t in r.refs:
                if p == 'routine.ptr' and t in recs and unit.own(recs[t]) \
                        and recs[t].a.get('is_prototype_instantiation') != 'TRUE':
                    own_regions.add(r.region)
    roots = []
    for r in recs.values():
        if r.region != 1:
            if r.region in own_regions and r.kind not in ('constant', 'expr-node'):
                roots.append(r.addr)
        elif r.kind in ('variable', 'constant', 'type', 'routine', 'field', 'static-assertion',
                        'dynamic-init') and unit.own(r):
            roots.append(r.addr)
    reached, refby = tv2.gate_walk(cx, roots, True)
    memo = {}
    out, seen = [], set()
    for a in reached:
        t = recs.get(a)
        if t is None or t.kind != 'type':
            continue
        why = bad(cx, a, memo)
        if not why:
            continue
        w = where_named(cx, a, refby)
        if w is None:
            continue
        key = (w[0], w[1], why)
        if key in seen:
            continue
        seen.add(key)
        ls = cx.lines(w[2])
        text = ls[w[1] - 1].strip() if 0 < w[1] <= len(ls) else ''
        name = t.a.get('source_corresp.name', t.a.get('name', ''))
        out.append(['TA', path, mode, why, name[:80], '%s:%d' % (w[0], w[1]), text[:110].replace('\t', ' ')])
    out.append(['RUN', path, mode, str(len(out))])
    return out


tv2.analyze = analyze

if __name__ == '__main__':
    tv2.main()
