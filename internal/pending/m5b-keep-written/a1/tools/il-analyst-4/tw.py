#!/usr/bin/env python3
"""tw.py IL_FILE [ROUTINE=f] : a compact tree of one routine of a completed IL display: its variables (with their
initializers and types), its statements and their expressions, every constant annotated with value, field (L, E0, N),
whether it keeps an expression (or a scope reference) and, if it does, that expression."""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ildisp, tv2

FIELD = {'cno_literal': 'L', 'cno_empty_initializer': 'Z', 'cno_enumerator': 'N', None: '-'}


class P:
    def __init__(self, recs):
        self.cx = tv2.Ctx(recs)
        self.recs = recs
        self.unit = self.cx.unit
        self.out = []

    def r(self, a):
        return self.recs.get(a)

    def ref(self, r, path):
        return self.cx.ref(r, path)

    def name(self, r):
        return r.a.get('source_corresp.name') or r.a.get('name') or ''

    def tname(self, a, d=0):
        t = self.r(a)
        if t is None or d > 8:
            return '?'
        k = t.a.get('ck', '?')
        n = self.name(t)
        if k == 'tk_array':
            b = self.ref(t, 'bound_constant')
            cnt = t.a.get('number_of_elements', '?')
            s = self.tname(self.ref(t, 'element_type'), d + 1) + '[' + cnt + ']'
            if b:
                s += '{bound ' + self.const(b, d + 1) + '}'
            return s
        if k == 'tk_pointer':
            return self.tname(self.ref(t, 'type_pointed_to'), d + 1) + ('&' if t.a.get('is_reference') == 'TRUE' else '*')
        if k == 'tk_typeref':
            return (n + '=' if n else '') + self.tname(self.ref(t, 'typeref_type'), d + 1)
        if n:
            return n
        if k == 'tk_integer':
            return t.a.get('int_kind', 'int')
        return k[3:]

    def const(self, a, d=0):
        c = self.r(a)
        if c is None:
            return '?const'
        if d > 14:
            return '...'
        ck = c.a.get('ck', '?')
        v = c.a.get('integer_value', c.a.get('float_value', c.a.get('value', '')))
        flag = FIELD.get(c.a.get('origin'), c.a.get('origin'))
        s = '%s %s [%s]' % (ck[3:], str(v)[:30], flag)
        if c.a.get('local_expr_ref') == 'TRUE' and c.addr in self.cx.lref:
            s += ' scope-expr:(' + self.expr(self.cx.lref[c.addr], d + 1) + ')'
        e = self.ref(c, 'expr')
        if e:
            s += ' expr:(' + self.expr(e, d + 1) + ')'
        if ck == 'ck_aggregate':
            mem, _ = self.cx.members(c)
            s += ' {' + ', '.join(self.const(m, d + 1) for m in mem[:8]) + '}'
        if ck == 'ck_dynamic_init':
            s += ' ' + self.dyn(self.ref(c, 'dynamic_init'), d + 1)
        if ck == 'ck_address':
            k = self.ref(c, 'constant')
            if k and not e:
                s += ' ->' + self.const(k, d + 1)
        return s

    def dyn(self, a, d=0):
        x = self.r(a)
        if x is None:
            return '?init'
        k = x.a.get('ck', '?')
        if k == 'dik_constant':
            return 'init{' + self.const(self.ref(x, 'constant'), d + 1) + '}'
        if k == 'dik_expression':
            return 'init{' + self.expr(self.ref(x, 'expression'), d + 1) + '}'
        if k in ('dik_constructor', 'dik_class_result_via_ctor'):
            args = []
            a2 = self.ref(x, 'args')
            while a2 and a2 in self.recs:
                args.append(self.expr(a2, d + 1))
                a2 = self.ref(self.r(a2), 'next')
            rt = self.r(self.ref(x, 'constructor') or self.ref(x, 'ptr'))
            return 'ctor %s(%s)' % (self.name(rt) if rt else '?', ', '.join(args))
        return k

    def expr(self, a, d=0):
        x = self.r(a)
        if x is None:
            return '?node'
        if d > 14:
            return '...'
        k = x.a.get('ck', '?')
        if k == 'enk_constant':
            return 'const<' + self.const(self.ref(x, 'constant'), d + 1) + '>'
        if k == 'enk_variable':
            v = self.r(self.ref(x, 'variable'))
            return 'var ' + (self.name(v) if v else '?')
        if k == 'enk_routine':
            v = self.r(self.ref(x, 'routine') or self.ref(x, 'routine.ptr') or self.ref(x, 'ptr'))
            return 'routine ' + (self.name(v) if v else '?')
        if k == 'enk_operation':
            ops = []
            o = self.ref(x, 'operands')
            while o and o in self.recs:
                ops.append(self.expr(o, d + 1))
                o = self.ref(self.r(o), 'next')
            return '%s(%s)' % (x.a.get('operation.kind', '?')[4:], ', '.join(ops))
        if k == 'enk_call':
            ops = []
            o = self.ref(x, 'function_and_args') or self.ref(x, 'operands')
            while o and o in self.recs:
                ops.append(self.expr(o, d + 1))
                o = self.ref(self.r(o), 'next')
            return 'call(%s)' % ', '.join(ops)
        if k == 'enk_sizeof':
            if x.a.get('is_type') == 'TRUE':
                ts = [t for q, t in x.refs if q == 'type']
                return 'sizeof-type ' + self.tname(ts[-1], d + 1)
            return 'sizeof(' + self.expr(self.ref(x, 'expr'), d + 1) + ')'
        if k in ('enk_temp_init', 'enk_initializer'):
            return k[4:] + ' ' + self.dyn(self.ref(x, 'dynamic_init'), d + 1)
        if k == 'enk_statement':
            return 'stmt-expr{' + self.stmt(self.ref(x, 'statement'), d + 1) + '}'
        if k == 'enk_builtin_operation':
            ops = []
            o = self.ref(x, 'operands')
            while o and o in self.recs:
                ops.append(self.expr(o, d + 1))
                o = self.ref(self.r(o), 'next')
            return '%s(%s)' % (x.a.get('builtin_operation.kind', '?'), ', '.join(ops))
        if k == 'enk_type_operand':
            return 'type ' + self.tname(self.ref(x, 'type'), d + 1)
        return k

    def stmt(self, a, d=0):
        s = self.r(a)
        if s is None:
            return ''
        if d > 10:
            return '...'
        k = s.a.get('ck', '?')
        out = [k[5:]]
        ex = self.ref(s, 'expr')
        if ex:
            out.append(self.expr(ex, d + 1))
        for p, t in s.refs:
            if p in ('expr', 'next', 'parent', 'source_sequence_entry'):
                continue
            tr = self.r(t)
            if tr is None:
                continue
            if tr.kind == 'statement':
                out.append(p + ': ' + self.stmts(t, d + 1))
            elif tr.kind == 'expr-node':
                out.append(p + ': ' + self.expr(t, d + 1))
            elif tr.kind == 'switch-case-entry' or tr.kind == 'constant':
                c = self.ref(tr, 'case_value') if tr.kind == 'switch-case-entry' else t
                out.append(p + ': ' + (self.const(c, d + 1) if c else '-'))
        return ' '.join(out)

    def stmts(self, a, d=0):
        out = []
        while a and a in self.recs and self.recs[a].kind == 'statement' and len(out) < 30:
            out.append(self.stmt(a, d))
            a = self.ref(self.r(a), 'next')
        return '; '.join(out)


def main():
    recs = ildisp.parse(open(sys.argv[1], errors='replace'))
    want = sys.argv[2] if len(sys.argv) > 2 else 'f'
    p = P(recs)
    for r in recs.values():
        if r.kind == 'scope' and r.a.get('ck') == 'sck_function':
            rt = p.r(p.ref(r, 'routine.ptr'))
            if rt is None or p.name(rt) != want:
                continue
            region = r.region
            for v in recs.values():
                if v.kind == 'variable' and v.region == region:
                    init = ''
                    if p.ref(v, 'constant'):
                        init = ' = ' + p.const(p.ref(v, 'constant'))
                    elif p.ref(v, 'dynamic'):
                        init = ' = ' + p.dyn(p.ref(v, 'dynamic'))
                    print('var %s : %s%s' % (p.name(v) or '<gen>', p.tname(p.ref(v, 'type')), init))
            for x in recs.values():
                if x.kind == 'statement' and x.region == region and p.ref(x, 'parent') is None:
                    print('body:', p.stmt(x.addr))
            for x in recs.values():
                if x.kind == 'local-expr-node-ref' and x.region == region:
                    refs = [(pp, t) for pp, t in x.refs if 'referrer' in pp]
                    for pp, t in refs:
                        tr = p.r(t)
                        if tr is None:
                            continue
                        what = p.tname(t) if tr.kind == 'type' else p.const(t)
                        print('scope-ref %s %s :: %s' % (pp, what, p.expr(p.ref(x, 'expr'))))


if __name__ == '__main__':
    main()
