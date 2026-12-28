#!/usr/bin/env python3
"""T-V, second pass: record 0084's C1 (a) to (g) and C3's array sentence, and the text check of every field value.

usage: tv2.py --list LIST --out FILE [--jobs N] [--fe BIN] [--batch N]
LIST holds "path<TAB>mode<TAB>extra options" lines.  Output lines (tab separated), first field the kind:
  RUN  path mode  n-gate n-under-a n-proto n-origin
  C1   path mode where-class reason ck type origin flags holders ops text where value
  ARR  path mode reason referrer-kind path text where
  TXT  path mode verdict origin ck type value text where
  M4   path mode ...
  CNT  path mode key count
  FAIL path mode status
"""
import argparse, os, re, shlex, shutil, subprocess, sys, tempfile, traceback, collections
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ildisp

HERE = os.path.dirname(os.path.abspath(__file__))
A3 = os.path.dirname(HERE)
S = os.path.dirname(A3)
PIN = os.path.join(S, 'pin')
CXX = '/usr/lib/llvm-21/include/c++/v1:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include'
CC = '/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include'
FE = os.path.join(A3, 's4', 'out', 'cerastes-fe')
TMP = os.path.join(A3, 'tmp')


def fe_command(path, mode, extra, fe):
    inc = CC if mode.startswith('c2') and not mode.startswith('c++') else CXX
    args = [fe, '--clang_version=210108',
            '--sys_include=' + os.path.join(PIN, 'vlibc-include', 'vlibc'),
            '--sys_include=' + os.path.join(PIN, 'vlibc-include')]
    args += ['--sys_include=' + d for d in inc.split(':')]
    args += ['--sys_include=' + os.path.join(S, 'il-analyst-3', 'cerastes', 'include')]
    args += ['--' + mode, '--il_display'] + shlex.split(extra) + [path]
    return args


INTS = re.compile(r'^u?(int|long|longlong|short|__int128_t|__uint128_t|signedchar|signed char|char|bool)$')


def is_int(t):
    return bool(INTS.match(t))


def num(s):
    s = (s or '').strip()
    m = re.match(r'-?\d+', s)
    return int(m.group(0)) if m else None


def fnum(s):
    s = (s or '').strip().strip('()').rstrip('FfLl')
    try:
        return float(s)
    except ValueError:
        return None


class Ctx:
    def __init__(self, recs):
        self.recs = recs
        self.unit = ildisp.Unit(recs)
        self.srccache = {}
        self.lref = {}          # constant addr -> expr addr (scope reference found as a node)
        self.lref_all = collections.defaultdict(list)
        for r in recs.values():
            if r.kind == 'local-expr-node-ref':
                ex = [t for p, t in r.refs if p == 'expr']
                for p, t in r.refs:
                    if 'referrer' in p and ex:
                        self.lref[t] = ex[0]
        self.exprrefs = collections.defaultdict(list)     # constant addr -> expr-node records naming it
        for r in recs.values():
            if r.kind == 'expr-node':
                for p, t in r.refs:
                    if p == 'constant':
                        self.exprrefs[t].append(r)
        self.enumdefs = collections.defaultdict(list)     # enum key -> [constant addr]
        self.prevdef = {}
        for r in recs.values():
            if r.kind == 'constant' and r.a.get('is_named_constant_definition') == 'TRUE':
                k = self.enum_key(r)
                self.enumdefs[k].append(r.addr)
        for r in recs.values():
            if r.kind == 'constant' and r.a.get('is_named_constant_definition') == 'TRUE':
                nx = [t for p, t in r.refs if p == 'next']
                if nx and nx[0] in recs and recs[nx[0]].kind == 'constant' and \
                        self.enum_key(recs[nx[0]]) == self.enum_key(r):
                    self.prevdef[nx[0]] = r.addr
        self.memo = {}
        self.fname_vars = None
        self.rfor_ends = None

    # ------------------------------------------------------------------ basic
    def ref(self, r, path):
        for p, t in r.refs:
            if p == path:
                return t
        return None

    def rec(self, addr):
        return self.recs.get(addr)

    def strip_typedef(self, addr, depth=0):
        r = self.recs.get(addr)
        while r is not None and r.a.get('ck') == 'tk_typeref' and depth < 60:
            t = self.ref(r, 'typeref_type')
            if t is None:
                break
            addr = t
            r = self.recs.get(addr)
            depth += 1
        return addr

    def enum_key(self, c):
        t = self.ref(c, 'type')
        t = self.strip_typedef(t)
        r = self.recs.get(t)
        if r is not None:
            a = self.ref(r, 'enum_info.affiliated_type')
            if a:
                return a
        return t

    def has_expr(self, c):
        return 'has.expr' in c.a or (c.a.get('local_expr_ref') == 'TRUE' and c.addr in self.lref)

    def name_of(self, c):
        return c.a.get('name') or c.a.get('source_corresp.name')

    def type_class(self, c):
        return self.unit.constant_type(c)

    def orig_class(self, c):
        t = self.ref(c, 'orig_type')
        return self.unit.type_class(t) if t else None

    def members(self, c):
        first, last = self.ref(c, 'first_constant'), self.ref(c, 'last_constant')
        out = []
        a = first
        seen = set()
        while a and a not in seen:
            seen.add(a)
            out.append(a)
            if a == last:
                break
            r = self.recs.get(a)
            a = self.ref(r, 'next') if r else None
        return out, (first is not None and (not out or out[-1] != last))

    def zero_by_kind(self, c):
        ck = c.a.get('ck')
        if ck == 'ck_integer':
            return num(c.a.get('integer_value')) == 0
        if ck == 'ck_float':
            v = c.a.get('float_value', '')
            return fnum(v) == 0.0 and '-' not in v
        if ck == 'ck_aggregate':
            return self.empty_but_bases(c)
        return False

    def empty_but_bases(self, c, depth=0):
        """C1 (c): no members, but for the empty aggregates of base classes (approximated: every member is such an
        aggregate itself)."""
        mem, _ = self.members(c)
        for m in mem:
            r = self.recs.get(m)
            if r is None or r.a.get('ck') != 'ck_aggregate' or depth > 20 or not self.empty_but_bases(r, depth + 1):
                return False
        return True

    # ------------------------------------------------------------------ (g)
    def fname_constants(self):
        if self.fname_vars is None:
            self.fname_vars = {}
            for r in self.recs.values():
                if r.kind == 'variable' and r.a.get('compiler_generated') == 'TRUE' and \
                        r.a.get('storage_class') == 'sc_static' and r.a.get('source_corresp.is_local_to_function') == 'TRUE' \
                        and not self.name_of(r) and r.a.get('is_compound_literal') != 'TRUE' \
                        and r.a.get('init_kind') == 'initk_static':
                    k = self.ref(r, 'constant')
                    if k:
                        self.fname_vars[k] = r
        return self.fname_vars

    def array_info(self, addr):
        """(count, has bound_constant, is array) of the type at addr after typedefs."""
        t = self.strip_typedef(addr)
        r = self.recs.get(t)
        if r is None or r.a.get('ck') != 'tk_array':
            return None
        return (num(r.a.get('number_of_elements')), self.ref(r, 'bound_constant') is not None, r)

    def rfor_end_constants(self):
        if self.rfor_ends is None:
            self.rfor_ends = {}
            for r in self.recs.values():
                if r.kind == 'statement' and r.a.get('ck') == 'stmk_range_based_for':
                    end = self.rec(self.ref(r, 'end'))
                    rng = self.rec(self.ref(r, 'range'))
                    if end is None or rng is None:
                        continue
                    dy = self.rec(self.ref(end, 'dynamic'))
                    ex = self.rec(self.ref(dy, 'expression')) if dy else None
                    if ex is None or ex.a.get('operation.kind') != 'eok_padd':
                        continue
                    op1 = self.rec(self.ref(ex, 'operands'))
                    op2 = self.rec(self.ref(op1, 'next')) if op1 else None
                    if op2 is None or op2.a.get('ck') != 'enk_constant':
                        continue
                    k = self.ref(op2, 'constant')
                    t = self.ref(rng, 'type')
                    tr = self.rec(self.strip_typedef(t))
                    if tr is not None and tr.a.get('ck') == 'tk_pointer':
                        t = self.ref(tr, 'type_pointed_to')
                    ai = self.array_info(t)
                    kc = self.rec(k)
                    if ai and kc is not None and ai[2].a.get('is_vla') != 'TRUE' \
                            and num(kc.a.get('integer_value')) == ai[0]:
                        self.rfor_ends[k] = r
        return self.rfor_ends

    # ------------------------------------------------------------------ C1
    def meets(self, addr, depth=0):
        """(True, clause) or (False, reason)."""
        if addr in self.memo:
            return self.memo[addr]
        c = self.recs.get(addr)
        if c is None:
            return (False, 'no record')
        self.memo[addr] = (False, 'cycle')
        res = self._meets(c, depth)
        self.memo[addr] = res
        return res

    def _meets(self, c, depth):
        ck = c.a.get('ck', '?')
        origin = c.a.get('origin')
        if ck == 'ck_template_param':
            return (True, 'TMPL')
        if self.has_expr(c):
            return (True, 'a')
        scoperef = c.a.get('local_expr_ref') == 'TRUE'
        if ck in ('ck_integer', 'ck_float', 'ck_string') and origin == 'cno_literal' and not scoperef:
            o = self.orig_class(c)
            if o is None:
                return (True, 'b')
            t = self.type_class(c)
            if is_int(o) and (is_int(t) or t == 'enum'):
                return (True, 'b') if is_int(t) else (True, 'b-enum-carry')
            return (False, 'literal with orig_type %s to %s' % (o, t))
        if origin == 'cno_empty_initializer':
            if self.zero_by_kind(c):
                return (True, 'c')
            return (False, 'empty_initializer value not zero')
        if c.a.get('is_named_constant_definition') == 'TRUE':
            supp = 'source_corresp.extra_positions' in c.a
            nowritten = not any(k in c.a for k in ('source_corresp.enum_value_range.start.seq',
                                                   'source_corresp.declarator_range.start.seq'))
            if supp and nowritten:
                p = self.prevdef.get(c.addr)
                v = num(c.a.get('integer_value'))
                if p is None:
                    return (True, 'd') if v == 0 else (False, 'first enumerator not 0: %s' % v)
                ok, why = self.meets(p, depth + 1)
                if not ok:
                    return (False, 'enumerator: previous one fails (%s)' % why[:80])
                if v != num(self.recs[p].a.get('integer_value')) + 1:
                    return (False, 'enumerator not previous plus one')
                return (True, 'd')
        if ck == 'ck_aggregate':
            if origin != 'cno_literal':
                return (False, 'aggregate without literal origin (%s, first=%s)' %
                        (origin, self.ref(c, 'first_constant') is not None))
            mem, broken = self.members(c)
            if not mem:
                return (False, 'literal-origin aggregate without members')
            if broken:
                return (False, 'member chain broken')
            for m in mem:
                ok, why = self.meets(m, depth + 1)
                if not ok:
                    return (False, 'aggregate member fails: ' + why[:100])
            return (True, 'e')
        if ck == 'ck_dynamic_init':
            d = self.rec(self.ref(c, 'dynamic_init'))
            k = d.a.get('ck') if d else None
            if k in ('dik_none', 'dik_expression', 'dik_constant', 'dik_constructor', 'dik_class_result_via_ctor'):
                return (True, 'e-dyn:' + k)
            return (False, 'run-time element of kind %s' % k)
        if ck == 'ck_init_repeat':
            k = self.ref(c, 'constant')
            ok, why = self.meets(k, depth + 1)
            return (ok, 'e-repeat' if ok else 'repeat of failing: ' + why[:80])
        if ck == 'ck_designator':
            if c.a.get('is_field_designator') == 'TRUE':
                return (True, 'e-desig')
            return (False, 'array designator')
        if origin == 'cno_enumerator' and not scoperef and c.a.get('is_named_constant_definition') != 'TRUE':
            t = self.type_class(c)
            key = self.enum_key(c)
            kr = self.recs.get(key)
            if t != 'enum' and not (kr is not None and kr.a.get('enum_type') == 'TRUE'):
                return (False, 'enumerator origin but type ' + t)
            nm = self.name_of(c)
            defs = [d for d in self.enumdefs.get(key, []) if self.name_of(self.recs[d]) == nm]
            if len(defs) != 1:
                return (False, 'enumerator name %s found %d times in its enum' % (nm, len(defs)))
            ok, why = self.meets(defs[0], depth + 1)
            if not ok:
                return (False, 'enumerator definition fails: ' + why[:80])
            if num(c.a.get('integer_value')) != num(self.recs[defs[0]].a.get('integer_value')):
                return (False, 'enumerator value differs')
            return (True, 'f')
        if ck == 'ck_string' and c.addr in self.fname_constants() and not scoperef:
            return (True, 'g-fname')
        if ck == 'ck_integer' and c.addr in self.rfor_end_constants() and not scoperef:
            return (True, 'g-rfor')
        if ck == 'ck_address':
            return (False, 'address constant without expression')
        if ck == 'ck_ptr_to_member':
            return (False, 'pointer to member without expression')
        return (False, 'no clause (origin %s)' % origin)

    # ------------------------------------------------------------------ text
    def lines(self, f):
        if f not in self.srccache:
            name = self.unit.filenames.get(f, '')
            try:
                with open(name, errors='replace') as h:
                    self.srccache[f] = h.read().split('\n')
            except OSError:
                self.srccache[f] = []
        return self.srccache[f]

    def text_at(self, s_seq, s_col, e_seq, e_col):
        f, line = self.unit.where(s_seq)
        f2, line2 = self.unit.where(e_seq)
        ls = self.lines(f)
        if f != f2 or not 0 < line <= len(ls) or not 0 < line2 <= len(ls) or line2 < line or line2 - line > 40:
            return None
        if line == line2:
            return ls[line - 1].encode()[s_col - 1:e_col].decode(errors='replace')
        parts = [ls[line - 1].encode()[s_col - 1:].decode(errors='replace')]
        parts += ls[line:line2 - 1]
        parts.append(ls[line2 - 1].encode()[:e_col].decode(errors='replace'))
        return '\n'.join(parts)

    def range_texts(self, a, start, end):
        """[(label, text)] for a range given by the two key prefixes of a record's fields."""
        def get(p, k):
            v = a.get(p + k)
            return int(v) if v is not None else None
        s, sc = get(start, 'seq'), get(start, 'column')
        e, ec = get(end, 'seq'), get(end, 'column')
        if not s or not e:
            return []
        out = []
        has_macro = (a.get(start + 'macro_context') or a.get(end + 'macro_context')
                     or a.get(start + 'orig_seq') or a.get(end + 'orig_seq'))
        if has_macro:
            os_, osc = get(start, 'orig_seq') or s, get(start, 'orig_column') or sc
            oe, oec = get(end, 'orig_seq') or e, get(end, 'orig_column') or ec
            t = self.text_at(os_, osc, oe, oec)
            if t is not None:
                out.append(('orig', t))
            t = self.text_at(s, sc, e, ec)
            if t is not None:
                out.append(('outer', t))
            # the outermost invocation's name: the identifier at the outer position
            t = self.text_at(s, sc, s, sc + 200)
            m = re.match(r'[A-Za-z_]\w*', t or '')
            if m:
                out.append(('name', m.group(0)))
        else:
            t = self.text_at(s, sc, e, ec)
            if t is not None:
                out.append(('pos', t))
        return out

    def const_texts(self, c):
        out = []
        if c.a.get('is_named_constant_definition') == 'TRUE':
            for k in ('source_corresp.enum_value_range', 'source_corresp.declarator_range'):
                out = self.range_texts(c.a, k + '.start.', k + '.end.')
                if out:
                    return out
            return []
        out = self.range_texts(c.a, 'source_corresp.decl_position.', 'end_position.')
        if not out:
            for e in self.exprrefs.get(c.addr, []):
                t = self.range_texts(e.a, 'expr_range.start.', 'expr_range.end.')
                if not t:
                    t = self.range_texts(e.a, 'position.', 'position.')
                    t = [('exprpos', x) for _, x in t]
                out += t
        return out

    def where_str(self, c):
        p = ildisp.pos_of(c)
        if p is None:
            for e in self.exprrefs.get(c.addr, []):
                s = e.a.get('expr_range.start.seq') or e.a.get('position.seq')
                if s:
                    f, line = self.unit.where(int(s))
                    return '%s:%d' % (os.path.basename(self.unit.filenames.get(f, '?')), line)
            return '?'
        f, line = self.unit.where(p[0])
        return '%s:%d:%d' % (os.path.basename(self.unit.filenames.get(f, '?')), line, p[1])


LITINT = re.compile(r"^(0[xX][0-9a-fA-F']+|0[bB][01']+|[0-9][0-9']*)([uUlLzZ]*|wb|WB|uwb|UWB|[uU]wb)$")
LITFLOAT = re.compile(r"^((\d[\d']*)?\.\d[\d']*([eE][+-]?\d+)?|\d[\d']*\.([eE][+-]?\d+)?|\d[\d']*[eE][+-]?\d+|"
                      r"0[xX][0-9a-fA-F']*\.?[0-9a-fA-F']*[pP][+-]?\d+)([fFlL]|[fF](16|32|64|128)|bf16|BF16)?$")
LITCHAR = re.compile(r"^(u8|[uUL])?'(\\.|\\x[0-9a-fA-F]+|[^'\\])+'$", re.S)
LITSTR = re.compile(r'^((u8|[uUL])?(R"([^(\s]*)\(.*?\)\4"|"(\\.|[^"\\\n])*")\s*)+$', re.S)
PREDEF_STR = {'__FILE__', '__BASE_FILE__', '__FILE_NAME__', '__DATE__', '__TIME__', '__TIMESTAMP__', '__VERSION__'}


def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', ' ', t, flags=re.S)
    t = re.sub(r'//[^\n]*', ' ', t)
    return t.strip()


def peel(t):
    t = strip_comments(t)
    while len(t) >= 2 and ((t[0] == '(' and t[-1] == ')') or (t[0] == '{' and t[-1] == '}')):
        inner = t[1:-1]
        depth = 0
        bad = False
        q = None
        i = 0
        while i < len(inner):
            ch = inner[i]
            if q:
                if ch == '\\':
                    i += 1
                elif ch == q:
                    q = None
            elif ch in '\'"':
                q = ch
            elif ch in '({':
                depth += 1
            elif ch in ')}':
                depth -= 1
                if depth < 0:
                    bad = True
                    break
            i += 1
        if bad or depth:
            break
        t = inner.strip()
    if t.endswith(','):
        t = t[:-1].strip()
    return t


def lit_value(t):
    """('int'|'float'|'str'|'null', value) of a literal token text, or None."""
    if LITINT.match(t):
        m = LITINT.match(t)
        d = m.group(1).replace("'", '')
        if d[:2].lower() == '0x':
            return ('int', int(d, 16))
        if d[:2].lower() == '0b':
            return ('int', int(d[2:], 2))
        if len(d) > 1 and d[0] == '0':
            return ('int', int(d, 8))
        return ('int', int(d))
    if t in ('true', 'false'):
        return ('int', 1 if t == 'true' else 0)
    if t in ('nullptr', '__null'):
        return ('int', 0)
    if LITFLOAT.match(t):
        d = re.sub(r"([fFlL]|[fF](16|32|64|128)|bf16|BF16)$", '', t).replace("'", '')
        try:
            return ('float', float.fromhex(d) if d[:2].lower() == '0x' else float(d))
        except ValueError:
            return None
    m = LITCHAR.match(t)
    if m:
        body = t[t.index("'") + 1:-1]
        vals = []
        i = 0
        while i < len(body):
            if body[i] == '\\':
                n = body[i + 1]
                simple = {'n': 10, 't': 9, 'r': 13, '0': 0, 'a': 7, 'b': 8, 'f': 12, 'v': 11, '\\': 92, "'": 39,
                          '"': 34, '?': 63, 'e': 27}
                if n == 'x':
                    mm = re.match(r'\\x([0-9a-fA-F]+)', body[i:])
                    vals.append(int(mm.group(1), 16))
                    i += len(mm.group(0))
                    continue
                if n in 'uU':
                    mm = re.match(r'\\[uU]([0-9a-fA-F]+)', body[i:])
                    vals.append(int(mm.group(1), 16))
                    i += len(mm.group(0))
                    continue
                if n in '01234567':
                    mm = re.match(r'\\([0-7]{1,3})', body[i:])
                    vals.append(int(mm.group(1), 8))
                    i += len(mm.group(0))
                    continue
                vals.append(simple.get(n, ord(n)))
                i += 2
                continue
            vals.append(ord(body[i]))
            i += 1
        if len(vals) != 1:
            return ('multichar', None)
        return ('char', vals[0])
    if LITSTR.match(t):
        return ('str', None)
    return None


def check_origin(cx, c):
    """Returns (verdict, text).  Verdicts beginning 'BAD' are the unsound candidates."""
    origin = c.a.get('origin')
    ck = c.a.get('ck')
    texts = cx.const_texts(c)
    shown = ' || '.join('%s:%s' % (l, t) for l, t in texts[:3])[:120].replace('\n', ' ').replace('\t', ' ')
    if origin == 'cno_empty_initializer':
        if not cx.zero_by_kind(c):
            return ('BAD-empty-nonzero', shown)
        if ck == 'ck_aggregate' and not cx.empty_but_bases(c):
            return ('BAD-empty-with-members', shown)
        if not texts:
            return ('ok-empty-notext', shown)
        for l, t in texts:
            s = strip_comments(t)
            if re.search(r'\{\s*\}\s*\)?$', s) or re.search(r'\{\s*\}', s):
                return ('ok-empty-braces', shown)
        return ('empty-other-text', shown)
    if origin == 'cno_enumerator':
        key = cx.enum_key(c)
        nm = cx.name_of(c)
        defs = [d for d in cx.enumdefs.get(key, []) if cx.name_of(cx.recs[d]) == nm]
        if len(defs) != 1 or num(cx.recs[defs[0]].a.get('integer_value')) != num(c.a.get('integer_value')):
            return ('BAD-enumerator-value', shown)
        if c.a.get('is_named_constant_definition') == 'TRUE':
            return ('BAD-enumerator-definition-3', shown)
        if not texts:
            return ('enum-notext', shown)
        for l, t in texts:
            s = peel(t)
            if re.match(r'^(::)?([A-Za-z_]\w*(<[^<>]*>)?\s*::\s*)*%s$' % re.escape(nm or '?'), s):
                return ('ok-enum', shown)
        for l, t in texts:
            s = peel(t)
            if re.match(r'^(::)?([A-Za-z_]\w*(<[^<>]*>)?\s*::\s*)*[A-Za-z_]\w*$', s):
                return ('enum-othername', shown)
        return ('enum-other-text', shown)
    if origin == 'cno_literal':
        if ck == 'ck_aggregate':
            if not texts:
                return ('agg-notext', shown)
            for l, t in texts:
                s = strip_comments(t)
                if l != 'name' and (s.endswith('}') or s.endswith(')')):
                    return ('ok-agg-braced', shown)
            first = cx.ref(c, 'first_constant')
            return ('agg-other-text', shown)
        if not texts:
            if ck == 'ck_string':
                v = c.a.get('value', '')
                for f in cx.unit.own_files:
                    if v and any(v in l for l in cx.lines(f)):
                        return ('ok-str-infile', shown)
            return ('NOTEXT', shown)
        val = num(c.a.get('integer_value'))
        for l, t in texts:
            if l == 'name':
                continue
            s = peel(t)
            lv = lit_value(s)
            if lv is None:
                continue
            kind, v = lv
            if ck == 'ck_integer':
                if kind in ('int',):
                    if v == val:
                        return ('ok-lit', shown)
                    return ('BAD-value', shown)
                if kind == 'char':
                    if val == v or (v > 127 and val == v - 256) or (v > 32767 and val == v - 65536) \
                            or (v >= 2 ** 31 and val == v - 2 ** 32):
                        return ('ok-lit', shown)
                    return ('BAD-value', shown)
                if kind == 'multichar':
                    return ('multichar', shown)
                return ('BAD-kind', shown)
            if ck == 'ck_float':
                if kind == 'float' or kind == 'int':
                    fv = fnum(c.a.get('float_value'))
                    if fv is not None and (fv == v or abs(fv - v) <= abs(v) * 1e-6):
                        return ('ok-lit', shown)
                    return ('BAD-value', shown)
                return ('BAD-kind', shown)
            if ck == 'ck_string':
                if kind == 'str':
                    return ('ok-str', shown)
                return ('BAD-kind', shown)
        # not a literal token at any range: a macro gives it (reviewed by name), or a candidate
        for l, t in texts:
            if l == 'name':
                if t == '__LINE__':
                    p = c.a.get('source_corresp.decl_position.seq')
                    if p and val != cx.unit.where(int(p))[1]:
                        return ('BAD-line', shown)
                return ('macro:' + t, shown)
        return ('BAD-notliteral', shown)
    return ('BAD-unknown-origin', shown)


def gate_walk(cx, roots, gate):
    recs = cx.recs
    unit = cx.unit
    reached = set()
    refby = collections.defaultdict(list)
    stack = list(roots)
    lrefs = [r for r in recs.values() if r.kind == 'local-expr-node-ref' and r.region == 1]
    while True:
        while stack:
            a = stack.pop()
            if a in reached:
                continue
            reached.add(a)
            r = recs.get(a)
            if r is None:
                continue
            own = r.kind != 'type' or unit.own(r) or r.region != 1
            isa = gate and r.kind == 'constant' and cx.has_expr(r)
            byref = isa and r.addr in cx.lref
            if byref:
                t = cx.lref[r.addr]
                refby[t].append((a, 'scope-ref.expr'))
                stack.append(t)
            for path, t in r.refs:
                k = ildisp.last(path)
                if k in ildisp.SKIP_REF or path in ildisp.SKIP_REF or path == 'routine.ptr' or path.startswith('based_types'):
                    continue
                if isa and path not in ('expr', 'type', 'orig_type', 'next'):
                    continue
                if byref and path == 'expr':
                    continue
                if gate and r.kind == 'static-assertion' and k == 'string_literal':
                    continue
                if gate and r.kind == 'attribute-arg' and recs.get(t) is not None and recs[t].kind == 'constant':
                    continue
                if k == 'next':
                    if r.kind == 'constant':
                        if r.a.get('is_named_constant_definition') == 'TRUE':
                            continue
                    elif r.kind not in ildisp.NEXT_KINDS:
                        continue
                if not own:
                    if not (k in ildisp.LIB_TYPE_KEYS or path.startswith('template_arg_list.')
                            or path.startswith('orig_template_arg_list.') or k == 'next'):
                        continue
                refby[t].append((a, path))
                if t not in reached:
                    stack.append(t)
        more = []
        for r in lrefs:
            if r.addr not in reached:
                for p, t in r.refs:
                    if 'referrer' in p and t in reached:
                        more.append(r.addr)
                        break
        if not more:
            break
        stack = more
    return reached, refby


def region_routines(cx):
    out = {}
    for r in cx.recs.values():
        if r.kind == 'scope' and r.a.get('ck') == 'sck_function':
            for p, t in r.refs:
                if p == 'routine.ptr' and t in cx.recs:
                    rt = cx.recs[t]
                    pp = ildisp.pos_of(rt)
                    where = 'nopos'
                    if pp is not None:
                        f, line = cx.unit.where(pp[0])
                        where = 'own' if f in cx.unit.own_files else 'sys'
                    out[r.region] = '%s(%s)' % (rt.a.get('source_corresp.name', rt.a.get('name', '?')), where)
    return out


def get_roots(cx):
    """(roots, proto_roots)"""
    recs = cx.recs
    unit = cx.unit
    own_regions, proto_regions = set(), set()
    for r in recs.values():
        if r.kind == 'scope' and r.a.get('ck') == 'sck_function':
            for p, t in r.refs:
                if p == 'routine.ptr' and t in recs and (unit.own(recs[t]) or ildisp.pos_of(recs[t]) is None):
                    if recs[t].a.get('is_prototype_instantiation') == 'TRUE':
                        proto_regions.add(r.region)
                    else:
                        own_regions.add(r.region)
    roots, proto = [], []
    for r in recs.values():
        if r.region != 1:
            # a function's own records; its constants and expression nodes are reached through what holds them
            # (a constant's own expression is not walked where the scope's reference holds the written one)
            if r.kind in ('constant', 'expr-node'):
                continue
            if r.region in own_regions:
                roots.append(r.addr)
            elif r.region in proto_regions:
                proto.append(r.addr)
        elif r.kind in ('variable', 'constant', 'type', 'routine', 'field', 'static-assertion',
                        'dynamic-init', 'template', 'attribute', 'attribute-arg') and unit.own(r):
            roots.append(r.addr)
    return roots, proto


def holders(cx, c, refby):
    out, ops = set(), set()
    for ref, path in refby.get(c.addr, []):
        r = cx.recs.get(ref)
        if r is None:
            continue
        k = ildisp.last(path)
        if r.kind == 'expr-node':
            out.add('expr-node')
            for r2, p2 in refby.get(ref, []):
                n = cx.recs.get(r2)
                if n is None:
                    continue
                if n.kind == 'expr-node':
                    ops.add(n.a.get('operation.kind', n.a.get('ck', '?')))
                else:
                    ops.add(n.kind + '.' + ildisp.last(p2))
        elif r.kind == 'constant':
            out.add('element' if k in ('first_constant', 'last_constant', 'next') else
                    ('address-target' if k == 'constant' else 'constant.' + path))
        elif r.kind == 'type':
            out.add('bound' if k == 'bound_constant' else
                    ('template-arg' if 'template_arg_list' in path else
                     ('enumerator' if k == 'constant_list' else 'type.' + path)))
        else:
            out.add(r.kind + '.' + k)
    return out, ops


# ---------------------------------------------------------------------- C3: array types without a written bound
def arr_types(cx, reached):
    out = []
    for a in reached:
        r = cx.recs.get(a)
        if r is None or r.kind != 'type' or r.a.get('ck') != 'tk_array':
            continue
        if cx.ref(r, 'bound_constant') is not None or r.a.get('is_vla') == 'TRUE' \
                or r.a.get('is_template_dependent_size_array') == 'TRUE':
            continue
        n = num(r.a.get('number_of_elements'))
        if not n:
            continue
        out.append(a)
    return out


def decayed(cx, e, refby):
    """Whether the expression node e is decayed to a pointer (its parent is an array-to-pointer conversion)."""
    return any(h is not None and h.kind == 'expr-node' and h.a.get('operation.kind') == 'eok_array_to_pointer'
               for h in (cx.recs.get(r2) for r2, p2 in refby.get(e.addr, [])))


def written_literal(cx, k, nodes=None):
    """C3 (ii): the string's token has a written position (record 0075 item 10 (d): the token of a predefined or
    command-line macro has none): some use stands in a file of the program, and what stands there is no predefined macro's
    name."""
    spots = []
    for e in (nodes or cx.exprrefs.get(k.addr, [])):
        spots.append((e.a, 'expr_range.start.'))
        spots.append((e.a, 'position.'))
    spots.append((k.a, 'source_corresp.decl_position.'))
    for a, pre in spots:
        seq = a.get(pre + 'orig_seq') or a.get(pre + 'seq')
        col = a.get(pre + 'orig_column') or a.get(pre + 'column')
        if not seq or seq == '0' or not col or not cx.unit.is_own_seq(int(seq)):
            continue
        t = (cx.text_at(int(seq), int(col), int(seq), int(col) + 200) or '').lstrip('( \t')
        m = re.match(r'[A-Za-z_]\w*', t)
        if m and (m.group(0) in PREDEF_STR or m.group(0) in cx.cmdline):
            continue
        return True
    return False


def var_ok(cx, v):
    """(ok, why) for a variable whose type is an array without a bound_constant (or an expression over it)."""
    if v.addr in [x.addr for x in cx.fname_constants().values()]:
        return True, 'iv'
    dt = cx.ref(v, 'declared_type')
    if dt:
        r = cx.recs.get(dt)
        if r is not None and r.a.get('ck') == 'tk_array' and not num(r.a.get('number_of_elements')) \
                and cx.ref(r, 'bound_constant') is None:
            return True, 'i'
        return False, 'declared_type is not an array without a count'
    return False, 'no declared_type (compiler_generated=%s)' % v.a.get('compiler_generated')


def const_ok(cx, k, refby):
    """A constant whose type is the array: (ii) string literal, or an aggregate that initializes a qualifying entity."""
    if k.a.get('ck') == 'ck_string':
        ok, why = cx.meets(k.addr)
        if not ok:
            return False, 'string fails C1'
        if why.startswith('g'):
            return True, 'iv'
        if not written_literal(cx, k):
            uses = [e for e in cx.exprrefs.get(k.addr, []) if refby.get(e.addr)]
            inits = [cx.recs.get(r2) for r2, p2 in refby.get(k.addr, [])]
            v = k.a.get('value', '')
            # an initializer's string (no expression node names it): its token is where the initializer is; taken as
            # written when the same quoted text stands in a file of the program (a predefined macro's does not)
            if not uses and inits and all(h is not None and h.kind in ('variable', 'dynamic-init', 'constant',
                                                                        'local-static-variable-init') for h in inits) \
                    and v and any(v in l for f in cx.unit.own_files for l in cx.lines(f)):
                return True, 'ii(initializer)'
            if uses and all(decayed(cx, e, refby) for e in uses):
                return True, 'v'
            return False, 'string whose token has no written position'
        if ildisp.pos_of(k) is None and not any(e.a.get('position.seq') or e.a.get('expr_range.start.seq')
                                               for e in cx.exprrefs.get(k.addr, [])):
            return True, 'ii-position-unknown'
        return True, 'ii'
    return None, ''


def expr_ok(cx, e, refby, depth=0):
    """Whether an expression node of array type (or over one) is 'an expression over one of these'."""
    if depth > 30:
        return False, 'depth'
    k = e.a.get('ck')
    if k == 'enk_variable':
        v = cx.recs.get(cx.ref(e, 'variable'))
        if v is None:
            return False, 'enk_variable without record'
        ai = cx.array_info(cx.ref(v, 'type'))
        if ai is None:
            return True, 'iii(non-array var)'
        if ai[1]:
            return True, 'iii(var with bound)'
        if v.addr in [x.addr for x in cx.fname_constants().values()] and not decayed(cx, e, refby):
            return False, 'function-name variable not decayed'
        return var_ok(cx, v)
    if k == 'enk_constant':
        c = cx.recs.get(cx.ref(e, 'constant'))
        if c is None:
            return False, 'enk_constant without record'
        if c.a.get('ck') == 'ck_string' and cx.meets(c.addr)[0] and not written_literal(cx, c, [e]):
            if decayed(cx, e, refby):
                return True, 'v'
            if not cx.meets(c.addr)[1].startswith('g'):
                return False, 'string whose token has no written position'
        ok, why = const_ok(cx, c, refby)
        if ok is None:
            ok2, why2 = cx.meets(c.addr)
            return ok2, 'iii(constant ' + c.a.get('ck', '?') + ')' if ok2 else why2
        return ok, why
    if k == 'enk_operation':
        op = e.a.get('operation.kind', '?')
        if op in ('eok_address_of', 'eok_array_to_pointer', 'eok_subscript', 'eok_parens', 'eok_indirect',
                  'eok_padd', 'eok_lvalue_adjust', 'eok_points_to_field', 'eok_dot_field'):
            o = cx.recs.get(cx.ref(e, 'operands'))
            if o is None:
                return False, op + ' without operand'
            return expr_ok(cx, o, refby, depth + 1)
        return False, 'operation ' + op
    if k == 'enk_new_delete':
        if cx.ref(e, 'number_of_elements') is None:
            return True, 'i(new[])'
        return False, 'new with a count expression'
    if k in ('enk_temp_init', 'enk_initializer'):
        return True, 'i(temp)'
    return False, 'node ' + str(k)


def check_array_type(cx, t, refby, depth=0, seen=None):
    """Yields (ok, why, referrer record, path) for every referrer of the array type t."""
    seen = seen or set()
    if t in seen or depth > 8:
        return
    seen.add(t)
    for ref, path in refby.get(t, []):
        r = cx.recs.get(ref)
        if r is None:
            continue
        k = ildisp.last(path)
        if r.kind == 'variable':
            if k == 'type':
                ok, why = var_ok(cx, r)
                yield ok, why, r, path
            elif k == 'declared_type':
                yield False, 'the type is a declared_type (written with a count)', r, path
            else:
                yield False, 'variable.' + path, r, path
        elif r.kind == 'constant':
            if k == 'type':
                ok, why = const_ok(cx, r, refby)
                if ok is None:
                    # aggregate: it must initialize a qualifying variable, compound literal or new[]
                    found = False
                    for r2, p2 in refby.get(r.addr, []):
                        h = cx.recs.get(r2)
                        if h is None:
                            continue
                        if h.kind == 'variable':
                            found = True
                            yield (*var_ok(cx, h), r, 'constant of variable')
                        elif h.kind == 'dynamic-init':
                            found = True
                            if h.a.get('is_compound_literal') == 'TRUE':
                                yield True, 'i(compound literal)', r, p2
                            else:
                                vs = [cx.recs[r3] for r3, p3 in refby.get(h.addr, [])
                                      if cx.recs.get(r3) is not None and cx.recs[r3].kind == 'variable']
                                es = [cx.recs[r3] for r3, p3 in refby.get(h.addr, [])
                                      if cx.recs.get(r3) is not None and cx.recs[r3].kind == 'expr-node']
                                if vs:
                                    yield (*var_ok(cx, vs[0]), r, 'constant of dynamic-init of variable')
                                elif es:
                                    yield (*expr_ok(cx, es[0], refby), r, 'constant of dynamic-init of expr')
                                else:
                                    yield False, 'aggregate in a dynamic-init without holder', r, p2
                        elif h.kind == 'constant':
                            yield False, 'array aggregate without bound as a member', r, p2
                        elif h.kind == 'expr-node':
                            found = True
                            yield (*expr_ok(cx, h, refby), r, p2)
                        else:
                            yield False, 'aggregate held by ' + h.kind, r, p2
                    if not found and not refby.get(r.addr):
                        yield False, 'aggregate held by nothing', r, path
                else:
                    yield ok, why, r, path
            elif k == 'orig_type':
                yield False, 'orig_type', r, path
            else:
                yield False, 'constant.' + path, r, path
        elif r.kind == 'expr-node':
            if k == 'type':
                ok, why = expr_ok(cx, r, refby)
                yield ok, why, r, path
            else:
                yield False, 'expr-node.' + path + ' (%s %s)' % (r.a.get('ck'), r.a.get('operation.kind', '')), r, path
        elif r.kind == 'type':
            if k in ('typeref_type', 'type_pointed_to'):
                sub = [x for x in refby.get(r.addr, [])]
                if not sub:
                    continue
                # a pointer or reference type: only as the type of an expression over the object is it accepted
                for r2, p2 in sub:
                    h = cx.recs.get(r2)
                    if h is None:
                        continue
                    if h.kind == 'expr-node' and ildisp.last(p2) == 'type':
                        ok, why = expr_ok(cx, h, refby)
                        yield ok, 'ptr-expr:' + why, h, p2
                    elif h.kind == 'constant' and ildisp.last(p2) == 'type':
                        yield True, 'ptr-const(judged by its own C1)', h, p2
                    elif h.kind == 'type':
                        yield from check_array_type(cx, r.addr, {r.addr: [(r2, p2)], **{a: b for a, b in refby.items()}},
                                                    depth + 1, seen)
                    else:
                        yield False, '%s of pointer/typedef to it: %s.%s' % (k, h.kind, p2), h, p2
            elif k == 'element_type':
                yield False, 'element of an array type', r, path
            else:
                yield False, 'type.' + path, r, path
        elif r.kind == 'field':
            yield False, 'a member of this type', r, path
        else:
            yield False, r.kind + '.' + path, r, path


def analyze(path, mode, recs, extra=''):
    out = []
    cx = Ctx(recs)
    cx.cmdline = {o[2:].split('=')[0] for o in shlex.split(extra) if o.startswith('-D')}
    unit = cx.unit
    roots, proto = get_roots(cx)
    greach, grefby = gate_walk(cx, roots, True)
    freach, frefby = gate_walk(cx, roots, False)
    preach, prefby = gate_walk(cx, proto, False) if proto else (set(), {})
    counts = collections.Counter()

    def consts(reach):
        for a in reach:
            c = recs.get(a)
            if c is not None and c.kind == 'constant':
                yield c

    gate_consts = list(consts(greach))
    for c in gate_consts:
        ok, why = cx.meets(c.addr)
        counts['gate:' + (why if ok else 'FAIL')] += 1
        if not ok:
            hs, ops = holders(cx, c, grefby)
            out.append(c1row(cx, path, mode, 'gate', c, why, hs, ops))
    gset = {c.addr for c in gate_consts}
    under = [c for c in consts(freach) if c.addr not in gset]
    for c in under:
        ok, why = cx.meets(c.addr)
        counts['under:' + (why if ok else 'FAIL')] += 1
        if not ok:
            hs, ops = holders(cx, c, frefby)
            out.append(c1row(cx, path, mode, 'under-a-or-unwalked', c, why, hs, ops))
    fset = {c.addr for c in consts(freach)}
    for c in consts(preach):
        if c.addr not in fset:
            counts['proto'] += 1

    for t in arr_types(cx, greach):
        for ok, why, r, p in check_array_type(cx, t, grefby):
            counts['arr:' + (why if ok else 'FAIL')] += 1
            if not ok:
                tr = recs[t]
                te = ''
                w = ''
                pp = ildisp.pos_of(r)
                if pp:
                    f, line = unit.where(pp[0])
                    w = '%s:%d:%d' % (os.path.basename(unit.filenames.get(f, '?')), line, pp[1])
                elif r.a.get('position.seq'):
                    f, line = unit.where(int(r.a['position.seq']))
                    w = '%s:%d' % (os.path.basename(unit.filenames.get(f, '?')), line)
                if w:
                    f2 = [fl for fl in unit.filenames if os.path.basename(unit.filenames[fl]) == w.split(':')[0]]
                    if f2:
                        ls = cx.lines(f2[0])
                        ln = int(w.split(':')[1])
                        if 0 < ln <= len(ls):
                            te = ls[ln - 1].strip()[:100]
                out.append(['ARR', path, mode, why, r.kind, p, te.replace('\t', ' '), w,
                            str(num(tr.a.get('number_of_elements')))])

    # record 0084 D: no enk_constant node to an enumerator's definition where the text holds more than the name, in the
    # gate and everywhere else in the IL
    for a, c in recs.items():
        if c.kind != 'constant' or c.a.get('is_named_constant_definition') != 'TRUE':
            continue
        nm = cx.name_of(c) or '?'
        for e in cx.exprrefs.get(a, []):
            texts = [t for l, t in cx.range_texts(e.a, 'expr_range.start.', 'expr_range.end.') if l != 'name']
            counts['defnode'] += 1
            if not texts:
                counts['defnode-notext'] += 1
                continue
            if not any(re.match(r'^(::)?([A-Za-z_]\w*(<[^<>]*>)?\s*::\s*)*%s$' % re.escape(nm), peel(t))
                       for t in texts):
                mac = e.a.get('expr_range.start.macro_context') or e.a.get('expr_range.start.orig_seq')
                outer = [t for l, t in cx.range_texts(e.a, 'expr_range.start.', 'expr_range.end.') if l == 'name']
                out.append(['Dm' if mac else 'D', path, mode, nm,
                            ' || '.join(texts + outer)[:100].replace('\t', ' ').replace('\n', ' '),
                            cx.where_str(c), 'gate' if a in greach else 'other'])
    # item 5: parentheses nodes (PARENS_IN_IL is FALSE in cerastes's configuration)
    np = sum(1 for r in recs.values() if r.kind == 'expr-node' and r.a.get('operation.kind') == 'eok_parens')
    if np:
        out.append(['PAREN', path, mode, str(np)])

    # the other direction: every constant of the IL that holds a value of the field, in every file
    seenk = set()
    for a, c in recs.items():
        if c.kind != 'constant':
            continue
        origin = c.a.get('origin')
        if not origin:
            continue
        counts['origin:' + origin] += 1
        if 'has.expr' in c.a or c.a.get('local_expr_ref') == 'TRUE':
            out.append(['M4', path, mode, origin, c.a.get('ck', '?'), cx.where_str(c),
                        'expr' if 'has.expr' in c.a else 'ref'])
        verdict, text = check_origin(cx, c)
        counts['txt:' + verdict] += 1
        if verdict.startswith('ok-'):
            continue
        key = (verdict, c.a.get('ck'), c.a.get('integer_value', c.a.get('float_value', c.a.get('value', ''))), text,
               cx.where_str(c))
        if key in seenk:
            continue
        seenk.add(key)
        out.append(['TXT', path, mode, verdict, origin, c.a.get('ck', '?'), cx.type_class(c),
                    str(key[2])[:40], text, key[4], 'gate' if a in greach else ('full' if a in freach else 'other')])

    out.append(['RUN', path, mode, str(len(gate_consts)), str(len(under)), str(counts['proto'])])
    for k, v in counts.items():
        out.append(['CNT', path, mode, k, str(v)])
    return out


def c1row(cx, path, mode, wc, c, why, hs, ops):
    ck = c.a.get('ck', '?')
    ty = cx.unit.constant_type(c)
    flags = [f for f in ildisp.FLAGS if c.a.get(f) == 'TRUE']
    if cx.ref(c, 'orig_type'):
        flags.append('orig_type=' + str(cx.orig_class(c)))
    if c.a.get('local_expr_ref') == 'TRUE':
        flags.append('local_expr_ref')
    texts = cx.const_texts(c)
    t = ' || '.join('%s:%s' % (l, x) for l, x in texts[:2])[:100].replace('\n', ' ').replace('\t', ' ')
    value = c.a.get('integer_value', c.a.get('float_value', c.a.get('value', '')))
    if not hasattr(cx, 'routines'):
        cx.routines = region_routines(cx)
    return ['C1', path, mode, wc, why[:140], ck, ty, str(c.a.get('origin', '')), ','.join(sorted(flags)),
            ','.join(sorted(hs)) or 'no-referrer', ','.join(sorted(ops)), t, cx.where_str(c), str(value)[:40],
            cx.routines.get(c.region, 'file')]


def run_batch(batch):
    fe = batch[0][3]
    tmp = tempfile.mkdtemp(prefix='tv', dir=TMP)
    res = []
    names = {}
    try:
        with open(os.path.join(tmp, 'jobs'), 'w') as jf:
            for i, (path, mode, extra, _) in enumerate(batch):
                out = os.path.join(tmp, '%d.il' % i)
                names[out] = (path, mode, extra)
                jf.write(out + '\t' + ' '.join(shlex.quote(x) for x in fe_command(path, mode, extra, fe)[1:]) + '\n')
        env = dict(os.environ, EDG_BASE=os.path.join(PIN, 'edg-base'), JOBS=os.path.join(tmp, 'jobs'))
        cmd = ['nice', '-n', '10', 'gdb', '-batch', '-nx', '-x', os.path.join(HERE, 'gdbcomplete.py'), fe]
        p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env, text=True,
                             errors='replace')
        for line in p.stdout:
            if not line.startswith('DONE\t'):
                continue
            _, out, status = line.rstrip('\n').split('\t', 2)
            path, mode, extra = names.pop(out)
            if not status.startswith('added='):
                res.append(['FAIL', path, mode, status])
            else:
                try:
                    with open(out, errors='replace') as f:
                        recs = ildisp.parse(f)
                    res.extend(analyze(path, mode, recs, extra) if recs else [['FAIL', path, mode, 'no records']])
                except Exception:  # noqa
                    res.append(['FAIL', path, mode, 'walk: ' + traceback.format_exc().replace('\n', ' | ')])
            if os.path.exists(out):
                os.unlink(out)
        p.wait()
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    for path, mode, _ in names.values():
        res.append(['FAIL', path, mode, 'no DONE line'])
    return len(batch), res


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--list', required=True)
    ap.add_argument('--out', required=True)
    ap.add_argument('--jobs', type=int, default=4)
    ap.add_argument('--fe', default=FE)
    ap.add_argument('--batch', type=int, default=10)
    a = ap.parse_args()
    os.makedirs(TMP, exist_ok=True)
    jobs = []
    for line in open(a.list):
        line = line.rstrip('\n')
        if line:
            p, m, x = (line.split('\t') + ['', ''])[:3]
            jobs.append((p, m, x, a.fe))
    batches = [jobs[i:i + a.batch] for i in range(0, len(jobs), a.batch)]
    done = 0
    mark = 0
    with Pool(a.jobs, maxtasksperchild=10) as pool, open(a.out, 'w') as out:
        for n, res in pool.imap_unordered(run_batch, batches, chunksize=1):
            for r in res:
                out.write('\t'.join(str(x).replace('\n', ' ').replace('\r', ' ') for x in r) + '\n')
            out.flush()
            done += n
            if done // 500 > mark:
                mark = done // 500
                print(done, '/', len(jobs), file=sys.stderr, flush=True)
    print('done', done, file=sys.stderr)


if __name__ == '__main__':
    main()
