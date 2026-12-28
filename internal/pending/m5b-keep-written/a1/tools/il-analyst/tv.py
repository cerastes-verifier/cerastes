#!/usr/bin/env python3
"""T-V: every constant without an expression and without a scope reference reachable from the test's own file.

usage: tv.py --list LIST --out TSV [--jobs N] [--fe BINARY]
LIST holds one "path<TAB>mode<TAB>extra options" line per run.  The front end is the pin's S/pin/cerastes-fe (or --fe),
given the include directories of `cerastes verify` in its order (vlibc's shim, vlibc, the platform, cerastes.h).
Output: one row per constant; failures (front end error, parser error) are rows with kind FAIL.
"""
import argparse, os, re, shlex, shutil, subprocess, sys, tempfile, traceback
from multiprocessing import Pool
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ildisp

S = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
PIN = os.path.join(S, 'pin')
CXX = '/usr/lib/llvm-21/include/c++/v1:/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include'
CC = '/usr/lib/llvm-21/lib/clang/21/include:/usr/local/include:/usr/include/x86_64-linux-gnu:/usr/include'
CERASTES_INC = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/include'
FE = os.path.join(PIN, 'cerastes-fe')
HERE = os.path.dirname(os.path.abspath(__file__))
TMP = os.path.join(os.path.dirname(HERE), 'tmp')
CK_SIMPLE = ('ck_integer', 'ck_float', 'ck_string', 'ck_aggregate')


def fe_command(path, mode, extra, fe):
    inc = CC if mode.startswith('c2') and not mode.startswith('c++') else CXX
    args = [fe, '--clang_version=210108',
            '--sys_include=' + os.path.join(PIN, 'vlibc-include', 'vlibc'),
            '--sys_include=' + os.path.join(PIN, 'vlibc-include')]
    args += ['--sys_include=' + d for d in inc.split(':')]
    args += ['--sys_include=' + CERASTES_INC]
    args += ['--' + mode, '--il_display'] + shlex.split(extra) + [path]
    return args


def text_class(t):
    if t is None:
        return 'n/a'
    s = t.strip()
    if re.fullmatch(r"(0[xX][0-9a-fA-F']+|0[bB][01']+|[0-9][0-9']*)([uUlLzZ]*|wb|uwb)", s):
        return 'lit-int'
    if re.fullmatch(r"([0-9][0-9']*)?(\.[0-9']*)?([eE][+-]?\d+)?[fFlL]?", s) and re.search(r'\d', s):
        return 'lit-float'
    if re.fullmatch(r"(u8|[uUL])?'(\\.|[^'\\])+'", s):
        return 'lit-char'
    if re.fullmatch(r'((u8|[uUL])?"(\\.|[^"\\])*"\s*)+', s):
        return 'lit-str'
    if s in ('true', 'false'):
        return 'lit-bool'
    if s in ('nullptr', 'NULL', '__null'):
        return 'lit-null'
    if re.fullmatch(r'\(\s*[^()]+\s*\)', s) and text_class(s[1:-1]).startswith('lit-'):
        return 'paren-lit'
    if re.fullmatch(r'[A-Za-z_]\w*', s):
        return 'ident'
    return 'other'


class Src:
    def __init__(self, unit):
        self.unit = unit
        self.cache = {}

    def lines(self, f):
        if f not in self.cache:
            name = self.unit.filenames.get(f, '')
            try:
                with open(name, errors='replace') as h:
                    self.cache[f] = h.read().split('\n')
            except OSError:
                self.cache[f] = []
        return self.cache[f]

    def text(self, r):
        a = r.a
        s = a.get('source_corresp.decl_position.seq')
        e = a.get('end_position.seq')
        if not s or not e or s == '0' or e == '0':
            return None
        if s != e:
            return None
        f, line = self.unit.where(int(s))
        ls = self.lines(f)
        if not 0 < line <= len(ls):
            return None
        c1 = int(a['source_corresp.decl_position.column'])
        c2 = int(a['end_position.column'])
        b = ls[line - 1].encode()
        return b[c1 - 1:c2].decode(errors='replace')


def holders(unit, recs, c, refby, reached):
    out = set()
    ops = set()
    named = 'name' in c.a or 'source_corresp.name' in c.a
    for ref, path in refby.get(c.addr, []):
        r = recs.get(ref)
        if r is None:
            continue
        k = ildisp.last(path)
        if r.kind == 'expr-node':
            out.add('expr-node')
            parent_op(unit, recs, ref, refby, ops)
        elif r.kind == 'variable':
            out.add('init(variable)')
        elif r.kind == 'local-static-variable-init':
            out.add('init(local-static)')
        elif r.kind == 'dynamic-init':
            out.add('init(dynamic-init)')
        elif r.kind == 'constant':
            if k in ('first_constant', 'last_constant', 'next'):
                out.add('element')
            elif k == 'constant':
                out.add('address-target')
            else:
                out.add('constant.' + path)
        elif r.kind == 'type':
            if k == 'bound_constant':
                out.add('bound')
            elif 'template_arg_list' in path:
                out.add('template-arg')
            elif k == 'constant_list':
                out.add('enumerator')
            else:
                out.add('type.' + path)
        elif r.kind == 'statement':
            out.add('statement.' + k)
        elif r.kind == 'switch-case-entry':
            out.add('case-value')
        elif r.kind == 'static-assertion':
            out.add('static-assert.' + k)
        elif r.kind == 'attribute-arg':
            out.add('attribute-arg')
        elif r.kind == 'field':
            out.add('field.' + k)
        elif r.kind == 'scope':
            out.add('scope-list')
        else:
            out.add(r.kind + '.' + k)
    return out, ops


def parent_op(unit, recs, node, refby, ops, depth=0):
    """The operation that holds an enk_constant node (walking the operand chain)."""
    if depth > 200:
        return
    for ref, path in refby.get(node, []):
        r = recs.get(ref)
        if r is None:
            continue
        k = ildisp.last(path)
        if r.kind == 'expr-node':
            if k == 'next':
                parent_op(unit, recs, ref, refby, ops, depth + 1)
            elif k == 'operands':
                ops.add(r.a.get('operation.kind', r.a.get('ck', '?')))
            else:
                ops.add(r.a.get('ck', '?') + '.' + k)
        elif r.kind == 'dynamic-init':
            if k == 'next':
                parent_op(unit, recs, ref, refby, ops, depth + 1)
            else:
                ops.add('dynamic-init.' + k)
        else:
            ops.add(r.kind + '.' + k)


def run_batch(batch):
    """One gdb session over a batch of (path, mode, extra, fe) jobs; all jobs of a batch use one fe."""
    fe = batch[0][3]
    tmp = tempfile.mkdtemp(prefix='tv', dir=TMP)
    res = []
    names = {}
    try:
        with open(os.path.join(tmp, 'jobs'), 'w') as jf:
            for i, (path, mode, extra, _) in enumerate(batch):
                out = os.path.join(tmp, '%d.il' % i)
                names[out] = (path, mode)
                jf.write(out + '\t' + ' '.join(shlex.quote(x) for x in fe_command(path, mode, extra, fe)[1:]) + '\n')
        env = dict(os.environ, EDG_BASE=os.path.join(PIN, 'edg-base'), JOBS=os.path.join(tmp, 'jobs'))
        cmd = ['nice', '-n', '10', 'gdb', '-batch', '-nx', '-x', os.path.join(HERE, 'gdbcomplete.py'), fe]
        p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env, text=True,
                             errors='replace')
        for line in p.stdout:
            if not line.startswith('DONE\t'):
                continue
            _, out, status = line.rstrip('\n').split('\t', 2)
            path, mode = names.pop(out)
            if not status.startswith('added='):
                res.append(['FAIL', path, mode, status])
            else:
                try:
                    with open(out, errors='replace') as f:
                        recs = ildisp.parse(f)
                    res.extend(rows(path, mode, recs) if recs else [['FAIL', path, mode, 'no records']])
                except Exception:  # noqa
                    res.append(['FAIL', path, mode, 'walk: ' + traceback.format_exc().replace('\n', ' | ')])
            if os.path.exists(out):
                os.unlink(out)
        p.wait()
    finally:
        shutil.rmtree(tmp, ignore_errors=True)
    for path, mode in names.values():
        res.append(['FAIL', path, mode, 'no DONE line'])
    return len(batch), res


def rows(path, mode, recs):
    unit = ildisp.Unit(recs)
    reached, refby, own_regions = unit.walk()
    src = Src(unit)
    out = []
    for a in reached:
        c = recs.get(a)
        if c is None or c.kind != 'constant':
            continue
        if 'has.expr' in c.a or c.a.get('local_expr_ref') == 'TRUE':
            continue
        out.append(row(unit, recs, c, refby, reached, src, path, mode))
    if not out:
        out.append(['NONE', path, mode, ''])
    return out


def row(unit, recs, c, refby, reached, src, path, mode):
    ck = c.a.get('ck', '?')
    ty = unit.constant_type(c)
    flags = [f for f in ildisp.FLAGS if c.a.get(f) == 'TRUE']
    if any(p == 'orig_type' for p, _ in c.refs):
        flags.append('orig_type')
    if ck == 'ck_integer' and c.a.get('integer_value', '').rstrip('UL') == '0':
        flags.append('zero')
    if 'source_corresp.name' in c.a or 'name' in c.a:
        flags.append('named')
    if ck == 'ck_address':
        flags.append(c.a.get('address.kind', '?'))
        if c.a.get('address.offset', '0') != '0':
            flags.append('offset')
        if any(p == 'subobject_path' for p, _ in c.refs):
            flags.append('subobject')
    if ck == 'ck_string':
        flags.append(c.a.get('literal_kind', '').replace(' ', '-'))
    if ck == 'ck_template_param':
        flags.append(c.a.get('kind2', '?'))
    # the display names the one IL field `enum_value_range` in C++ and `declarator_range` in C
    if c.a.get('enum_value_range.start.seq', '0') != '0' or (
            c.a.get('is_named_constant_definition') == 'TRUE' and c.a.get('declarator_range.start.seq', '0') != '0'):
        flags.append('has_init')
    pos = ildisp.pos_of(c)
    where = ''
    if pos is None:
        pk = 'none'
    else:
        f, line = unit.where(pos[0])
        pk = 'own' if f in unit.own_files else 'sys'
        if 'source_corresp.decl_position.macro_context' in c.a:
            pk += '+macro'
        if 'end_position.seq' not in c.a or c.a.get('end_position.seq') == '0':
            pk += '-noend'
        where = '%s:%d:%d' % (os.path.basename(unit.filenames.get(f, '?')), line, pos[1])
    t = src.text(c)
    hs, ops = holders(unit, recs, c, refby, reached)
    value = c.a.get('integer_value', c.a.get('float_value', c.a.get('value', '')))
    return ['K', path, mode, ck, ty, ','.join(sorted(flags)), pk, ','.join(sorted(hs)) or 'no-referrer',
            ','.join(sorted(ops)), text_class(t), (t or '').replace('\t', ' ')[:60], value[:40], where,
            'func' if c.region != 1 else 'file']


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
                out.write('\t'.join(r) + '\n')
            done += n
            if done // 500 > mark:
                mark = done // 500
                out.flush()
                print(done, '/', len(jobs), file=sys.stderr, flush=True)
    print('done', done, file=sys.stderr)


if __name__ == '__main__':
    main()
