#!/usr/bin/env python3
"""dump.py IL [IL ...]: what stands at each site of a probe, from a completed IL display.

Per own-file variable: its initializer constant and the bound constants of its (declared) type; per type that the file
declares (typedef, field): bound and bit-field constants; per statement of a function: the expression trees.  A constant
is shown as <ck value "name" origin DEF e={tree} r={tree}> (e: its own expression, r: the scope reference's)."""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ildisp, tv2


class D:
    def __init__(self, path):
        self.recs = ildisp.parse(open(path, errors='replace'))
        self.cx = tv2.Ctx(self.recs)
        self.unit = self.cx.unit

    def r(self, a):
        return self.recs.get(a)

    def ref(self, rec, p):
        return self.cx.ref(rec, p)

    def line(self, seq):
        if not seq:
            return '?'
        f, line = self.unit.where(int(seq))
        return str(line) if f in self.unit.own_files else 'sys'

    def const(self, a, depth=0):
        c = self.r(a)
        if c is None:
            return '<?%s>' % a
        ck = c.a.get('ck', '?')[3:]
        v = c.a.get('integer_value', c.a.get('float_value', c.a.get('value', '')))
        s = '<%s %s' % (ck, v[:30])
        if self.cx.name_of(c):
            s += ' "%s"' % self.cx.name_of(c)
        o = c.a.get('origin')
        s += ' ' + (o[4:] if o else '-')
        if c.a.get('is_named_constant_definition') == 'TRUE':
            s += ' DEF'
        e = self.ref(c, 'expr')
        if e and depth < 12:
            s += ' e={%s}' % self.expr(e, depth + 1)
        if c.a.get('local_expr_ref') == 'TRUE':
            x = self.cx.lref.get(a)
            s += ' r={%s}' % (self.expr(x, depth + 1) if x and depth < 12 else '?')
        if ck == 'aggregate':
            mem, _ = self.cx.members(c)
            s += ' [%s]' % ', '.join(self.const(m, depth + 1) for m in mem[:8])
        if ck == 'init_repeat':
            s += ' rep=' + self.const(self.ref(c, 'constant'), depth + 1)
        return s + '>'

    def expr(self, a, depth=0):
        e = self.r(a)
        if e is None:
            return '?%s' % a
        if depth > 20:
            return '...'
        k = e.a.get('ck', '?')
        if k == 'enk_constant':
            return 'K' + self.const(self.ref(e, 'constant'), depth + 1)
        if k == 'enk_variable':
            v = self.r(self.ref(e, 'variable'))
            return 'V:' + str(self.cx.name_of(v) if v else '?')
        if k == 'enk_routine':
            return 'F'
        if k == 'enk_field':
            return 'field'
        if k == 'enk_type_operand':
            return 'type'
        if k == 'enk_c11_generic':
            res = self.ref(e, 'c11_generic.result')
            ops = self.list(self.ref(e, 'c11_generic.operands'), depth + 1)
            return '_Generic@%s:%s(result=%s; ops=%s)' % (self.line(e.a.get('position.seq')), e.a.get('position.column'),
                                                          self.expr(res, depth + 1), ops[0] if ops else '')
        if k == 'enk_operation':
            op = e.a.get('operation.kind', '?')[4:]
            return '%s(%s)' % (op, ', '.join(self.list(self.ref(e, 'operands'), depth + 1)))
        kids = [self.expr(t, depth + 1) for p, t in e.refs
                if self.r(t) is not None and self.r(t).kind == 'expr-node' and p != 'next']
        consts = [self.const(t, depth + 1) for p, t in e.refs
                  if self.r(t) is not None and self.r(t).kind == 'constant']
        return '%s(%s)' % (k[4:], ', '.join(kids + consts))

    def list(self, a, depth):
        out = []
        seen = set()
        while a and a not in seen:
            seen.add(a)
            out.append(self.expr(a, depth))
            r = self.r(a)
            a = self.ref(r, 'next') if r else None
        return out

    def type_consts(self, t, depth=0):
        r = self.r(t)
        if r is None or depth > 6:
            return []
        ck = r.a.get('ck')
        out = []
        if ck == 'tk_array':
            b = self.ref(r, 'bound_constant')
            n = r.a.get('number_of_elements')
            out.append('[%s bound=%s]' % (n, self.const(b) if b else '-'))
            out += self.type_consts(self.ref(r, 'element_type'), depth + 1)
        elif ck == 'tk_pointer':
            out += self.type_consts(self.ref(r, 'type_pointed_to'), depth + 1)
        elif ck == 'tk_typeref':
            out += self.type_consts(self.ref(r, 'typeref_type'), depth + 1)
        return out

    def own_rec(self, r):
        p = ildisp.pos_of(r)
        return p is not None and self.unit.is_own_seq(p[0])

    def dump(self):
        out = []
        for r in self.recs.values():
            p = ildisp.pos_of(r)
            if r.kind == 'variable' and self.own_rec(r):
                s = 'var %s@%s' % (self.cx.name_of(r), self.line(p[0]))
                t = self.type_consts(self.ref(r, 'type'))
                if t:
                    s += ' T' + ''.join(t)
                k = self.ref(r, 'constant')
                if k:
                    s += ' = ' + self.const(k)
                d = self.r(self.ref(r, 'dynamic_init') or self.ref(r, 'dynamic'))
                if d is not None:
                    x = self.ref(d, 'expression')
                    k = self.ref(d, 'constant')
                    s += ' = dyn(%s%s)' % (self.expr(x) if x else '', self.const(k) if k else '')
                if t or ' = ' in s:
                    out.append((int(p[0]), s))
            elif r.kind == 'field' and self.own_rec(r):
                s = 'field %s@%s' % (self.cx.name_of(r), self.line(p[0]))
                t = self.type_consts(self.ref(r, 'type'))
                b = self.ref(r, 'bit_size_constant')
                if t:
                    s += ' T' + ''.join(t)
                if b:
                    s += ' bits=' + self.const(b)
                if t or b:
                    out.append((int(p[0]), s))
            elif r.kind == 'type' and r.a.get('ck') == 'tk_typeref' and self.own_rec(r):
                t = self.type_consts(self.ref(r, 'typeref_type'))
                if t:
                    out.append((int(p[0]), 'typedef %s@%s T%s' % (self.cx.name_of(r), self.line(p[0]), ''.join(t))))
            elif r.kind == 'constant' and r.a.get('is_named_constant_definition') == 'TRUE' and self.own_rec(r):
                out.append((int(p[0]), 'enumerator@%s %s' % (self.line(p[0]), self.const(r.addr))))
            elif r.kind == 'statement':
                seq = r.a.get('position.seq')
                if not seq or not self.unit.is_own_seq(int(seq)):
                    continue
                x = self.ref(r, 'expr')
                extra = []
                k = self.ref(r, 'constant') or self.ref(r, 'range_start') or self.ref(r, 'case_value')
                if k:
                    extra.append(self.const(k))
                if x or extra:
                    out.append((int(seq), 'stmt@%s %s %s %s' % (self.line(seq), r.a.get('ck', '?')[5:],
                                                               self.expr(x) if x else '', ' '.join(extra))))
            elif r.kind == 'switch-case-entry':
                k = self.ref(r, 'case_value')
                if k:
                    out.append((0, 'case ' + self.const(k)))
            elif r.kind == 'routine' and self.own_rec(r):
                pass
        for _, s in sorted(out, key=lambda x: x[0]):
            print(s)
        n = sum(1 for r in self.recs.values() if r.kind == 'expr-node' and r.a.get('ck') == 'enk_c11_generic')
        print('-- enk_c11_generic nodes: %d' % n)


if __name__ == '__main__':
    for f in sys.argv[1:]:
        if len(sys.argv) > 2:
            print('=====', f)
        D(f).dump()
