"""Parser and reachability walk over an --il_display listing (il-analyst, M5b keep-written A0).

Records are keyed by address. Constants reachable from the test's own file are found by following the display's
addresses, not by position. See tv.py for the driver and the output; keep this file general: the second pass adds C1's
clauses on top of the same walk.
"""
import re

HEADER = re.compile(r'^(file|func)-scope ([a-z0-9\-]+)@([0-9a-f]+)$')
REF = re.compile(r'(?:file|func)-scope [a-z0-9\-]+@([0-9a-f]+)')
FIELD = re.compile(r'^( *)([A-Za-z_][\w. \-]*?):(?:\s+(\S.*?))?\s*$')
SUBHEAD = re.compile(r'^( *)([A-Za-z_][\w.\-]*)\s*$')

# Records of these kinds are never needed.
SKIP_KINDS = {'macro', 'source-sequence-entry', 'pragma', 'src-seq-end-of-construct', 'src-seq-secondary-decl',
              'src-seq-sublist', 'id-name', 'other-text'}

# Reference fields that point back or sideways: never followed.
SKIP_REF = {'parent_scope', 'enclosing_routine', 'parent', 'source_sequence_entry', 'assoc_routine', 'primary_scope',
            'name', 'prev', 'entity', 'assoc_template', 'based_types', 'assoc_param_type', 'parent_lifetime',
            'destructions', 'child_lifetime', 'parent_destruction_sublist', 'lifetime', 'routine', 'variable',
            'field', 'label', 'assoc_block', 'template', 'routine.ptr', 'ptr', 'referrer',
            'constant-expr referrer', 'array-bound referrer'}

NEXT_KINDS = {'expr-node', 'statement', 'param-type', 'attribute', 'attribute-arg', 'attribute-group',
              'dynamic-init', 'local-expr-node-ref', 'switch-case-entry', 'exception-specification'}

LIB_TYPE_KEYS = {'element_type', 'bound_constant', 'type_pointed_to', 'typeref_type', 'return_type',
                 'param_type_list', 'type', 'class_type', 'noexcept_arg', 'exception_specification'}

FLAGS = ('is_simple_zero', 'nullptr_keyword', 'native_nullptr_keyword', 'null_keyword', 'implicit_cast',
         'explicit_cast_applied', 'partial_aggr_value', 'implicit_aggr_element', 'is_result_of_constexpr_call',
         'folded_statement_expression', 'non_arithmetic', 'is_partially_initialized',
         'explicit_braces_on_aggregate', 'from_undefined_preproc_id', 'is_named_constant_definition',
         'null_pointer_constant_ruled_out', 'ptr_to_mem_constant_construct')


class Rec:
    __slots__ = ('addr', 'region', 'kind', 'refs', 'a')

    def __init__(self, addr, region, kind):
        self.addr, self.region, self.kind = addr, region, kind
        self.refs = []      # (path, addr)
        self.a = {}         # scalar fields: path -> value (first occurrence), 'ck' / 'kind2' for the kind fields


def parse(lines):
    recs = {}
    region = 1
    cur = None
    stack = []           # (indent, name) of the enclosing blocks
    pending = None       # key whose value is on the next line
    for line in lines:
        line = line.rstrip('\n')
        if not line:
            cur = None
            stack = []
            pending = None
            continue
        c0 = line[0]
        if c0 != ' ':
            if c0 == 'I' and line.startswith('Intermediate language for memory region'):
                m = re.match(r'Intermediate language for memory region (\d+)', line)
                region = int(m.group(1))
                cur = None
                continue
            m = HEADER.match(line)
            if m:
                pending = None
                stack = []
                kind = m.group(2)
                if kind in SKIP_KINDS:
                    cur = None
                    continue
                cur = Rec(m.group(3), region, kind)
                recs[cur.addr] = cur
                continue
        if cur is None:
            continue
        m = FIELD.match(line)
        if m is None:
            m2 = SUBHEAD.match(line)
            if m2 and pending is None:
                ind = len(m2.group(1))
                while stack and stack[-1][0] >= ind:
                    stack.pop()
                stack.append((ind, m2.group(2)))
                continue
            if pending is not None:
                add(cur, pending, line.strip())
                pending = None
            continue
        ind, key, val = len(m.group(1)), m.group(2), m.group(3)
        if ind >= 20 and pending is not None:
            # continuation line that itself looks like "key: value" (a reference with a name)
            add(cur, pending, line.strip())
            pending = None
            continue
        while stack and stack[-1][0] >= ind:
            stack.pop()
        path = '.'.join([n for _, n in stack] + [key])
        if val is None:
            stack.append((ind, key))
            pending = path
            continue
        pending = None
        add(cur, path, val)
    return recs


def add(rec, path, val):
    if val.startswith('file-scope ') or val.startswith('func-scope '):
        m = REF.match(val)
        if m:
            rec.refs.append((path, m.group(1)))
            if path == 'expr' or path == 'constant':
                rec.a.setdefault('has.' + path, True)
            if path == 'file_name':
                q = val.find('"')
                rec.a['file_name'] = val[q + 1:-1] if q >= 0 else ''
            if path.endswith('name'):
                q = val.find('"')
                rec.a['name'] = val[q + 1:-1] if q >= 0 else ''
            return
    if path == 'kind':
        if 'ck' in rec.a:
            rec.a['kind2'] = val
        else:
            rec.a['ck'] = val
    rec.a.setdefault(path, val)


def last(path):
    return path.rsplit('.', 1)[-1]


def pos_of(r):
    """(seq, column) of a record's declaration position, or None."""
    a = r.a
    for k in ('source_corresp.decl_position.seq', 'position.seq'):
        if k in a:
            s = int(a[k])
            if s:
                return s, int(a.get(k[:-3] + 'column', '0'))
    return None


class Unit:
    def __init__(self, recs):
        self.recs = recs
        files = {}
        for r in recs.values():
            if r.kind == 'source-file':
                files[r.addr] = r
        self.own_files = {a for a, r in files.items() if r.a.get('from_system_include_dir') != 'TRUE'}
        self.seqs = []    # (first, last, line_number, file addr, file name)
        for r in recs.values():
            if r.kind == 'seq-number-lookup-entry':
                f = [t for p, t in r.refs if p == 'source_file']
                if f:
                    name = files[f[0]].a.get('file_name', '') if f[0] in files else ''
                    self.seqs.append((int(r.a['first']), int(r.a['last']), int(r.a['line_number']), f[0]))
        self.seqs.sort()
        self.filenames = {}
        for a, r in files.items():
            for p, t in r.refs:
                pass
            self.filenames[a] = r.a.get('file_name', '')

    def where(self, seq):
        """(file addr, line) of a sequence number."""
        import bisect
        i = bisect.bisect_right(self.seqs, (seq, 1 << 40)) - 1
        while i >= 0:
            first, lst, line, f = self.seqs[i]
            if first <= seq <= lst:
                return f, line + seq - first
            i -= 1
        return None, 0

    def is_own_seq(self, seq):
        f, _ = self.where(seq)
        return f in self.own_files

    def own(self, r):
        p = pos_of(r)
        return p is not None and self.is_own_seq(p[0])

    def walk(self):
        """Returns (reached: set of addresses, refby: addr -> list of (referrer addr, path), own_regions)."""
        recs = self.recs
        own_regions = set()
        for r in recs.values():
            if r.kind == 'scope' and r.a.get('ck') == 'sck_function':
                for p, t in r.refs:
                    if p == 'routine.ptr' and t in recs and (self.own(recs[t]) or pos_of(recs[t]) is None):
                        own_regions.add(r.region)
        roots = []
        for r in recs.values():
            if r.region != 1:
                if r.region in own_regions:
                    roots.append(r.addr)
            elif r.kind in ('variable', 'constant', 'type', 'routine', 'field', 'static-assertion',
                            'dynamic-init', 'template', 'attribute', 'attribute-arg') and self.own(r):
                roots.append(r.addr)
        reached = set()
        refby = {}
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
                own = r.kind != 'type' or self.own(r) or r.region != 1
                for path, t in r.refs:
                    k = last(path)
                    if k in SKIP_REF or path in SKIP_REF or path == 'routine.ptr' or path.startswith('based_types'):
                        continue
                    if k == 'next':
                        if r.kind == 'constant':
                            if 'name' in r.a:
                                continue
                        elif r.kind not in NEXT_KINDS:
                            continue
                    if not own:
                        if not (k in LIB_TYPE_KEYS or path.startswith('template_arg_list.')
                                or path.startswith('orig_template_arg_list.') or k == 'next'):
                            continue
                    refby.setdefault(t, []).append((a, path))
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
        return reached, refby, own_regions

    # -------------------------------------------------------------- types
    def type_class(self, addr, depth=0):
        r = self.recs.get(addr)
        if r is None or depth > 40:
            return '?'
        a = r.a
        k = a.get('ck', '?')
        if k == 'tk_typeref':
            t = [t for p, t in r.refs if p == 'typeref_type']
            return self.type_class(t[0], depth + 1) if t else 'typeref'
        if k == 'tk_integer':
            if a.get('bool_type') == 'TRUE':
                return 'bool'
            if a.get('enum_type') == 'TRUE':
                return 'enum'
            ik = a.get('int_kind', '')
            if ik in ('char', 'signed char', 'unsigned char') or a.get('wchar_t_type') or a.get('char8_t_type'):
                return 'char'
            if ik:
                return ik.replace('unsigned ', 'u').replace(' ', '')
            return 'int'
        if k == 'tk_pointer':
            if a.get('is_reference') == 'TRUE':
                return 'reference'
            t = [t for p, t in r.refs if p == 'type_pointed_to']
            inner = self.type_class(t[0], depth + 1) if t else '?'
            return 'fnptr' if inner == 'func' else 'ptr'
        if k in ('tk_struct', 'tk_class'):
            return 'class'
        if k == 'tk_routine':
            return 'func'
        return k[3:]

    def constant_type(self, c):
        t = [t for p, t in c.refs if p == 'type']
        return self.type_class(t[0]) if t else '?'
